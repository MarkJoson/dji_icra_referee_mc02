/* One-shot launcher. No networking, upgrade protocol, or hardware access. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

static void close_inherited(void)
{
    DIR *d = opendir("/proc/self/fd");
    if (d) {
        struct dirent *e;
        while ((e = readdir(d))) {
            char *end;
            long fd = strtol(e->d_name, &end, 10);
            if (*end == 0 && fd >= 3 && fd != dirfd(d)) close((int)fd);
        }
        closedir(d);
    } else {
        struct rlimit lim;
        if (getrlimit(RLIMIT_NOFILE, &lim) || lim.rlim_max == RLIM_INFINITY)
            _exit(1); /* Never launch with an unknown set of inherited resources. */
        for (rlim_t fd = 3; fd < lim.rlim_max; ++fd) close((int)fd);
    }
}

static unsigned long long start_time(pid_t pid)
{
    char path[64], buf[4096], *p, *end;
    snprintf(path, sizeof path, "/proc/%ld/stat", (long)pid);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    if (!fgets(buf, sizeof buf, f)) { fclose(f); return 0; }
    fclose(f);
    p = strrchr(buf, ')');
    if (!p) return 0;
    p += 2;
    for (int field = 3; field < 22; ++field) {
        p = strchr(p, ' ');
        if (!p) return 0;
        ++p;
    }
    return strtoull(p, &end, 10);
}

int main(int argc, char **argv)
{
    int wifi_only = argc == 4 && !strcmp(argv[1], "--wifi");
    if (argc != 3 && !wifi_only) {
        fprintf(stderr, "usage: launch [--wifi] PARENT_PID ROOT_PREFIX\n");
        return 2;
    }
    char *end;
    long parent = strtol(argv[wifi_only ? 2 : 1], &end, 10);
    if (*end || parent <= 1 || parent > INT_MAX) return 2;
    const char *root = argv[wifi_only ? 3 : 2];
    if (*root && *root != '/') return 2;
    unsigned long long stamp = start_time((pid_t)parent);
    if (!stamp) return 1;
    close_inherited();
    sigset_t empty;
    sigemptyset(&empty);
    sigprocmask(SIG_SETMASK, &empty, NULL);
    signal(SIGCHLD, SIG_DFL);
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
    signal(SIGTERM, SIG_DFL);
    signal(SIGHUP, SIG_DFL);
    char log[PATH_MAX], script[PATH_MAX];
    if (snprintf(log, sizeof log, "%s/tmp/rm-maint", root) >= (int)sizeof log)
        return 2;
    if (mkdir(log, 0700) && errno != EEXIST) return 1;
    if (snprintf(log, sizeof log, "%s/tmp/rm-maint/launcher.log", root) >= (int)sizeof log ||
        snprintf(script, sizeof script, "%s/etc/rm-maint/%s", root,
                 wifi_only ? "boot-wifi.sh" : "runtime.sh") >= (int)sizeof script)
        return 2;
    int input = open("/dev/null", O_RDONLY);
    int output = open(log, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (input < 0 || output < 0) return 1;
    if (dup2(input, 0) < 0 || dup2(output, 1) < 0 || dup2(output, 2) < 0) return 1;
    if (input > 2) close(input);
    if (output > 2) close(output);
    pid_t child = fork();
    if (child < 0) return 1;
    if (child > 0) return 0;
    if (setsid() < 0) _exit(1);
    child = fork();
    if (child < 0) _exit(1);
    if (child > 0) _exit(0);
    umask(077);
    if (chdir("/") || setenv("RM_MAINT_ROOT", root, 1)) _exit(1);
    for (int i = 0; i < 60; ++i) {
        if (start_time((pid_t)parent) != stamp) {
            execl("/bin/sh", "sh", script, (char *)NULL);
            perror("exec runtime");
            _exit(1);
        }
        sleep(1);
    }
    fprintf(stderr, "installer did not exit within 60 seconds; services not started\n");
    return 1;
}
