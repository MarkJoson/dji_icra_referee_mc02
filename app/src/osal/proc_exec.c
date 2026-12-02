/*
 * RM MC02 v2 - fork/exec helpers, replacing fix_system()/popen().
 */
#include "rm/osal/proc_exec.h"

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "rm/osal/osal.h"

#define RM_PROC_EXIT_EXEC_FAILED 127
#define RM_PROC_POLL_SLICE_MS 100
#define RM_PROC_REAP_SLICE_MS 5

static void decode_wait_status(int wait_status, rm_proc_status_t *status)
{
    if (status == NULL) {
        return;
    }
    status->exit_code = 0;
    status->signaled = 0;
    status->signal = 0;
    if (WIFEXITED(wait_status)) {
        status->exit_code = WEXITSTATUS(wait_status);
    } else if (WIFSIGNALED(wait_status)) {
        status->signaled = 1;
        status->signal = WTERMSIG(wait_status);
    }
}

/*
 * Reap pid within timeout_ms (0 = forever).  On timeout the child is
 * killed with SIGKILL and *timed_out is set.
 */
static rm_err_t reap_child(pid_t pid, uint32_t timeout_ms,
                           rm_proc_status_t *status, int *timed_out)
{
    uint64_t deadline = 0;
    int wait_status = 0;

    if (timed_out != NULL) {
        *timed_out = 0;
    }
    if (timeout_ms != 0u) {
        deadline = rm_now_ms() + (uint64_t)timeout_ms;
    }

    for (;;) {
        pid_t rc = waitpid(pid, &wait_status, WNOHANG);

        if (rc == pid) {
            decode_wait_status(wait_status, status);
            return RM_OK;
        }
        if (rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == ECHILD) {
                /* Already reaped elsewhere; report a generic success. */
                decode_wait_status(0, status);
                return RM_OK;
            }
            return RM_ERR_IO;
        }
        if (timeout_ms != 0u && rm_now_ms() >= deadline) {
            (void)kill(pid, SIGKILL);
            while (waitpid(pid, &wait_status, 0) < 0 && errno == EINTR) {
                /* retry */
            }
            decode_wait_status(wait_status, status);
            if (timed_out != NULL) {
                *timed_out = 1;
            }
            return RM_ERR_TIMEOUT;
        }
        rm_sleep_ms(RM_PROC_REAP_SLICE_MS);
    }
}

static int argv_valid(const char *const argv[])
{
    return argv != NULL && argv[0] != NULL && argv[0][0] != '\0';
}

rm_err_t rm_proc_run(const char *const argv[], uint32_t timeout_ms,
                     rm_proc_status_t *status)
{
    pid_t pid;

    if (!argv_valid(argv)) {
        return RM_ERR_PARAM;
    }
    pid = fork();
    if (pid < 0) {
        return RM_ERR_IO;
    }
    if (pid == 0) {
        execvp(argv[0], (char *const *)argv);
        _exit(RM_PROC_EXIT_EXEC_FAILED);
    }
    return reap_child(pid, timeout_ms, status, NULL);
}

static int make_pipe_cloexec(int fds[2])
{
    int i;

    if (pipe(fds) != 0) {
        return -1;
    }
    for (i = 0; i < 2; i++) {
        int flags = fcntl(fds[i], F_GETFD);
        if (flags < 0 || fcntl(fds[i], F_SETFD, flags | FD_CLOEXEC) < 0) {
            close(fds[0]);
            close(fds[1]);
            return -1;
        }
    }
    return 0;
}

rm_err_t rm_proc_capture(const char *const argv[], char *out, size_t cap,
                         size_t *out_len, int merge_stderr,
                         uint32_t timeout_ms, rm_proc_status_t *status)
{
    int pipe_fds[2];
    pid_t pid;
    size_t stored = 0;
    uint64_t deadline = 0;
    int timed_out = 0;
    rm_err_t rc;
    int child_done = 0;

    if (!argv_valid(argv) || (cap > 0 && out == NULL)) {
        return RM_ERR_PARAM;
    }
    if (out_len != NULL) {
        *out_len = 0;
    }
    if (make_pipe_cloexec(pipe_fds) != 0) {
        return RM_ERR_IO;
    }

    pid = fork();
    if (pid < 0) {
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        return RM_ERR_IO;
    }
    if (pid == 0) {
        if (dup2(pipe_fds[1], STDOUT_FILENO) < 0) {
            _exit(RM_PROC_EXIT_EXEC_FAILED);
        }
        if (merge_stderr && dup2(pipe_fds[1], STDERR_FILENO) < 0) {
            _exit(RM_PROC_EXIT_EXEC_FAILED);
        }
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        execvp(argv[0], (char *const *)argv);
        _exit(RM_PROC_EXIT_EXEC_FAILED);
    }

    close(pipe_fds[1]);
    if (timeout_ms != 0u) {
        deadline = rm_now_ms() + (uint64_t)timeout_ms;
    }

    while (!child_done) {
        struct pollfd pfd;
        int poll_ms = -1;
        int poll_rc;
        char chunk[256];
        ssize_t nread;

        if (timeout_ms != 0u) {
            uint64_t now = rm_now_ms();
            uint64_t remaining;

            if (now >= deadline) {
                timed_out = 1;
                break;
            }
            remaining = deadline - now;
            if (remaining > RM_PROC_POLL_SLICE_MS) {
                remaining = RM_PROC_POLL_SLICE_MS;
            }
            poll_ms = (int)remaining;
        }

        pfd.fd = pipe_fds[0];
        pfd.events = POLLIN;
        pfd.revents = 0;
        poll_rc = poll(&pfd, 1, poll_ms);
        if (poll_rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        if (poll_rc == 0) {
            continue;
        }

        nread = read(pipe_fds[0], chunk, sizeof(chunk));
        if (nread > 0) {
            size_t space = cap > 0 ? cap - 1 : 0;

            if (stored < space) {
                size_t fit = (size_t)nread;
                if (fit > space - stored) {
                    fit = space - stored;
                }
                memcpy(out + stored, chunk, fit);
                stored += fit;
            }
        } else if (nread == 0) {
            child_done = 1;
        } else if (errno != EINTR && errno != EAGAIN &&
                   errno != EWOULDBLOCK) {
            break;
        }
    }

    close(pipe_fds[0]);
    if (out != NULL && cap > 0) {
        out[stored] = '\0';
    }
    if (out_len != NULL) {
        *out_len = stored;
    }

    if (timed_out) {
        (void)kill(pid, SIGKILL);
        (void)reap_child(pid, 0, status, NULL);
        return RM_ERR_TIMEOUT;
    }

    rc = reap_child(pid, timeout_ms, status, &timed_out);
    if (timed_out) {
        return RM_ERR_TIMEOUT;
    }
    return rc;
}

rm_err_t rm_proc_capture_env_key(const char *const argv[], const char *key,
                                 char *out, size_t cap, size_t *out_len,
                                 int merge_stderr, uint32_t timeout_ms,
                                 rm_proc_status_t *status)
{
    int pipe_fds[2];
    pid_t pid;
    size_t key_len;
    size_t key_pos = 0u;
    size_t value_len = 0u;
    uint64_t deadline = 0;
    int timed_out = 0;
    int child_done = 0;
    int found = 0;
    int state = 0; /* 0 line start, 1 matching key, 2 in value, 3 skip */
    int read_error = 0;
    rm_err_t rc;

    if (!argv_valid(argv) || key == NULL || key[0] == '\0' ||
        (cap > 0u && out == NULL)) {
        return RM_ERR_PARAM;
    }
    if (out != NULL && cap > 0u) {
        memset(out, 0, cap);
    }
    if (out_len != NULL) {
        *out_len = 0;
    }
    key_len = strlen(key);
    if (make_pipe_cloexec(pipe_fds) != 0) {
        return RM_ERR_IO;
    }

    pid = fork();
    if (pid < 0) {
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        return RM_ERR_IO;
    }
    if (pid == 0) {
        if (dup2(pipe_fds[1], STDOUT_FILENO) < 0) {
            _exit(RM_PROC_EXIT_EXEC_FAILED);
        }
        if (merge_stderr && dup2(pipe_fds[1], STDERR_FILENO) < 0) {
            _exit(RM_PROC_EXIT_EXEC_FAILED);
        }
        close(pipe_fds[0]);
        close(pipe_fds[1]);
        execvp(argv[0], (char *const *)argv);
        _exit(RM_PROC_EXIT_EXEC_FAILED);
    }

    close(pipe_fds[1]);
    if (timeout_ms != 0u) {
        deadline = rm_now_ms() + (uint64_t)timeout_ms;
    }

    while (!child_done) {
        struct pollfd pfd;
        int poll_ms = -1;
        int poll_rc;
        char chunk[256];
        ssize_t nread;
        ssize_t i;

        if (timeout_ms != 0u) {
            uint64_t now = rm_now_ms();
            uint64_t remaining;

            if (now >= deadline) {
                timed_out = 1;
                break;
            }
            remaining = deadline - now;
            if (remaining > RM_PROC_POLL_SLICE_MS) {
                remaining = RM_PROC_POLL_SLICE_MS;
            }
            poll_ms = (int)remaining;
        }

        pfd.fd = pipe_fds[0];
        pfd.events = POLLIN;
        pfd.revents = 0;
        poll_rc = poll(&pfd, 1, poll_ms);
        if (poll_rc < 0) {
            if (errno == EINTR) {
                continue;
            }
            read_error = 1;
            break;
        }
        if (poll_rc == 0) {
            continue;
        }

        nread = read(pipe_fds[0], chunk, sizeof(chunk));
        if (nread > 0) {
            /*
             * Parse the stream incrementally: an environment key may
             * appear after hundreds of preceding lines (well past any
             * fixed capture buffer), and a line may straddle reads.
             */
            for (i = 0; i < nread; i++) {
                unsigned char ch = (unsigned char)chunk[i];

                if (found) {
                    /* First golden grep/awk match wins; just drain. */
                    continue;
                }
                if (ch == '\n') {
                    if (state == 2) {
                        found = 1;
                    }
                    state = 0;
                    key_pos = 0u;
                    continue;
                }
                switch (state) {
                case 0:
                    if (ch == (unsigned char)key[0]) {
                        state = 1;
                        key_pos = 1u;
                    } else {
                        state = 3;
                    }
                    break;
                case 1: {
                    unsigned char want =
                        key_pos < key_len
                            ? (unsigned char)key[key_pos]
                            : (unsigned char)'=';

                    if (ch == want) {
                        key_pos++;
                        if (key_pos > key_len) {
                            state = 2;
                            value_len = 0u;
                        }
                    } else {
                        state = 3;
                    }
                    break;
                }
                case 2:
                    if (cap > 0u && value_len + 1u < cap) {
                        out[value_len] = (char)ch;
                        value_len++;
                    }
                    break;
                default: /* state 3: skip the rest of this line */
                    break;
                }
            }
        } else if (nread == 0) {
            /* A final line without a trailing newline still counts. */
            if (state == 2) {
                found = 1;
            }
            child_done = 1;
        } else if (errno != EINTR && errno != EAGAIN &&
                   errno != EWOULDBLOCK) {
            read_error = 1;
            break;
        }
    }

    close(pipe_fds[0]);
    if (out != NULL && cap > 0u) {
        out[value_len] = '\0';
    }
    if (out_len != NULL) {
        *out_len = value_len;
    }

    if (timed_out) {
        (void)kill(pid, SIGKILL);
        (void)reap_child(pid, 0, status, NULL);
        return RM_ERR_TIMEOUT;
    }

    rc = reap_child(pid, timeout_ms, status, &timed_out);
    if (timed_out) {
        return RM_ERR_TIMEOUT;
    }
    if (rc != RM_OK || read_error) {
        return RM_ERR_IO;
    }
    return found ? RM_OK : RM_ERR_NOENT;
}

rm_err_t rm_proc_spawn(const char *const argv[], pid_t *pid_out,
                       int *write_fd, int *read_fd)
{
    int in_pipe[2];
    int out_pipe[2];
    pid_t pid;

    if (pid_out == NULL || write_fd == NULL || read_fd == NULL ||
        !argv_valid(argv)) {
        return RM_ERR_PARAM;
    }
    *pid_out = -1;
    *write_fd = -1;
    *read_fd = -1;

    if (make_pipe_cloexec(in_pipe) != 0) {
        return RM_ERR_IO;
    }
    if (make_pipe_cloexec(out_pipe) != 0) {
        close(in_pipe[0]);
        close(in_pipe[1]);
        return RM_ERR_IO;
    }

    pid = fork();
    if (pid < 0) {
        close(in_pipe[0]);
        close(in_pipe[1]);
        close(out_pipe[0]);
        close(out_pipe[1]);
        return RM_ERR_IO;
    }
    if (pid == 0) {
        if (dup2(in_pipe[0], STDIN_FILENO) < 0 ||
            dup2(out_pipe[1], STDOUT_FILENO) < 0) {
            _exit(RM_PROC_EXIT_EXEC_FAILED);
        }
        close(in_pipe[0]);
        close(in_pipe[1]);
        close(out_pipe[0]);
        close(out_pipe[1]);
        execvp(argv[0], (char *const *)argv);
        _exit(RM_PROC_EXIT_EXEC_FAILED);
    }

    close(in_pipe[0]);
    close(out_pipe[1]);
    *pid_out = pid;
    *write_fd = in_pipe[1];
    *read_fd = out_pipe[0];
    return RM_OK;
}

rm_err_t rm_proc_terminate(pid_t pid, int sig)
{
    if (pid <= 0) {
        return RM_ERR_PARAM;
    }
    (void)kill(pid, sig);
    return reap_child(pid, 2000u, NULL, NULL);
}

rm_err_t rm_file_read(const char *path, void *buf, size_t cap,
                      size_t *out_len)
{
    int fd;
    size_t total = 0;

    if (path == NULL || (cap > 0 && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    if (out_len != NULL) {
        *out_len = 0;
    }
    fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    while (total < cap) {
        ssize_t nread = read(fd, (char *)buf + total, cap - total);

        if (nread > 0) {
            total += (size_t)nread;
            continue;
        }
        if (nread == 0) {
            break;
        }
        if (errno == EINTR) {
            continue;
        }
        close(fd);
        return RM_ERR_IO;
    }
    close(fd);
    if (out_len != NULL) {
        *out_len = total;
    }
    return RM_OK;
}

rm_err_t rm_file_write(const char *path, const void *data, size_t len)
{
    int fd;
    size_t total = 0;

    if (path == NULL || (len > 0 && data == NULL)) {
        return RM_ERR_PARAM;
    }
    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    while (total < len) {
        ssize_t nwritten = write(fd, (const char *)data + total, len - total);

        if (nwritten > 0) {
            total += (size_t)nwritten;
            continue;
        }
        if (nwritten < 0 && errno == EINTR) {
            continue;
        }
        close(fd);
        return RM_ERR_IO;
    }
    close(fd);
    return RM_OK;
}

rm_err_t rm_file_write_str(const char *path, const char *text)
{
    if (text == NULL) {
        return RM_ERR_PARAM;
    }
    return rm_file_write(path, text, strlen(text));
}
