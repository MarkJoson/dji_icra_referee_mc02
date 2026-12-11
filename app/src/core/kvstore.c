/*
 * RM MC02 v2 - persistent parameter store, byte-compatible with param.dat.
 */
#include "rm/core/kvstore.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "rm/core/endian.h"
#include "rm/osal/osal.h"

#define RM_KV_PATH_MAX 256u
#define RM_KV_BACKUP_MAX (RM_KV_PATH_MAX + 2u)
#define RM_KV_COPY_CHUNK 256u

typedef struct kv_header {
    uint32_t next_off;
    uint32_t rec_size;
    uint32_t id;
} kv_header_t;

struct rm_kv {
    int fd;
    int dirfd;
    /*
     * Set when the backing file could only be opened read-only (a
     * read-only rootfs, or a file the caller may not write).  The golden
     * param_init() keeps a handle with fd == -1 in this case and lets
     * every write fail instead of aborting the boot.
     */
    int readonly;
    char path[RM_KV_PATH_MAX];
    char name[RM_KV_PATH_MAX];
    char backup_name[RM_KV_BACKUP_MAX];
    rm_mutex_t mutex;
};

/*
 * Split a store path into its directory and final component.  The store
 * keeps an open directory descriptor so all create/rename/unlink
 * operations are directory-relative: this is required on the QEMU smoke
 * harness, whose -L root prefix only maps paths that already exist, but
 * it also avoids full-path TOCTOU/symlink surprises on the device.
 */
static int kv_split_path(const char *path, char *dir, size_t dir_cap,
                         char *name, size_t name_cap,
                         char *backup_name, size_t backup_cap)
{
    const char *slash = strrchr(path, '/');
    const char *base = slash != NULL ? slash + 1 : path;
    size_t dir_len;
    size_t name_len = strlen(base);

    if (slash == NULL) {
        dir_len = 1u;
        if (dir_cap < 2u) {
            return -1;
        }
        dir[0] = '.';
    } else if (slash == path) {
        dir_len = 1u;
        if (dir_cap < 2u) {
            return -1;
        }
        dir[0] = '/';
    } else {
        dir_len = (size_t)(slash - path);
        if (dir_len + 1u > dir_cap) {
            return -1;
        }
        memcpy(dir, path, dir_len);
    }
    dir[dir_len] = '\0';
    if (name_len == 0u || name_len + 1u > name_cap ||
        name_len + 2u > backup_cap) {
        return -1;
    }
    memcpy(name, base, name_len + 1u);
    (void)snprintf(backup_name, backup_cap, "%s~", name);
    return 0;
}

static int kv_openat_path(int dirfd, const char *name, int flags,
                          mode_t mode)
{
    return openat(dirfd, name, flags | O_CLOEXEC, mode);
}

static int kv_read_header(int fd, uint32_t off, kv_header_t *hdr)
{
    uint8_t raw[RM_CFG_PARAM_RECORD_SIZE];
    ssize_t nread;

    do {
        nread = pread(fd, raw, sizeof(raw), (off_t)off);
    } while (nread < 0 && errno == EINTR);
    if (nread == 0) {
        return 0;
    }
    if (nread != (ssize_t)sizeof(raw)) {
        return -1;
    }
    hdr->next_off = rm_get_be32(raw);
    hdr->rec_size = rm_get_be32(raw + 4u);
    hdr->id = rm_get_be32(raw + 8u);
    return 1;
}

static int kv_write_header(int fd, uint32_t off, uint32_t next_off,
                           uint32_t rec_size, uint32_t id)
{
    uint8_t raw[RM_CFG_PARAM_RECORD_SIZE];
    ssize_t nwritten;

    rm_put_be32(raw, next_off);
    rm_put_be32(raw + 4u, rec_size);
    rm_put_be32(raw + 8u, id);
    do {
        nwritten = pwrite(fd, raw, sizeof(raw), (off_t)off);
    } while (nwritten < 0 && errno == EINTR);
    return nwritten == (ssize_t)sizeof(raw) ? 0 : -1;
}

static rm_err_t kv_file_size(int fd, uint32_t *size)
{
    struct stat st;

    if (fstat(fd, &st) != 0 || st.st_size < 0) {
        return RM_ERR_IO;
    }
    if ((uint64_t)st.st_size > UINT32_MAX) {
        return RM_ERR_NOSPC;
    }
    *size = (uint32_t)st.st_size;
    return RM_OK;
}

static int kv_header_plausible(const kv_header_t *hdr, uint32_t off,
                               uint32_t file_size)
{
    if (hdr->rec_size < RM_CFG_PARAM_RECORD_SIZE) {
        return 0;
    }
    if (off > UINT32_MAX - hdr->rec_size) {
        return 0;
    }
    return off + hdr->rec_size <= file_size;
}

static rm_err_t kv_sync_parent(rm_kv_t *kv)
{
    if (kv == NULL || kv->dirfd < 0) {
        return RM_ERR_IO;
    }
    return fsync(kv->dirfd) == 0 ? RM_OK : RM_ERR_IO;
}

static rm_err_t kv_copy_range(int src_fd, uint32_t src_off, uint32_t length,
                              int dst_fd)
{
    uint8_t buffer[RM_KV_COPY_CHUNK];
    uint32_t done = 0;

    while (done < length) {
        uint32_t chunk = length - done;
        ssize_t nread;
        ssize_t nwritten;

        if (chunk > sizeof(buffer)) {
            chunk = sizeof(buffer);
        }
        do {
            nread = pread(src_fd, buffer, chunk, (off_t)(src_off + done));
        } while (nread < 0 && errno == EINTR);
        if (nread <= 0) {
            return RM_ERR_IO;
        }
        do {
            nwritten = write(dst_fd, buffer, (size_t)nread);
        } while (nwritten < 0 && errno == EINTR);
        if (nwritten != nread) {
            return RM_ERR_IO;
        }
        done += (uint32_t)nread;
    }
    return RM_OK;
}

static rm_err_t kv_repair_locked(rm_kv_t *kv)
{
    uint32_t off = 0;
    uint32_t file_size;
    int changed = 0;
    rm_err_t rc;

    /* A read-only handle (or fd == -1) must never write/truncate. */
    if (kv->readonly) {
        return RM_OK;
    }
    rc = kv_file_size(kv->fd, &file_size);
    if (rc != RM_OK) {
        return rc;
    }
    for (;;) {
        kv_header_t hdr;
        int result = kv_read_header(kv->fd, off, &hdr);
        uint32_t expected;

        if (result == 0) {
            break;
        }
        if (result < 0 || !kv_header_plausible(&hdr, off, file_size)) {
            /* Drop a truncated/corrupt tail; never invent records. */
            if (ftruncate(kv->fd, (off_t)off) != 0) {
                return RM_ERR_IO;
            }
            changed = 1;
            break;
        }
        expected = off + hdr.rec_size;
        if (hdr.next_off != expected) {
            if (kv_write_header(kv->fd, off, expected, hdr.rec_size,
                                hdr.id) != 0) {
                return RM_ERR_IO;
            }
            changed = 1;
        }
        off = expected;
    }
    if (changed) {
        (void)fsync(kv->fd);
    }
    return RM_OK;
}

rm_kv_t *rm_kv_open(const char *path)
{
    rm_kv_t *kv;
    char dir[RM_KV_PATH_MAX];
    const char *selected = path != NULL ? path : RM_CFG_PATH_PARAM;

    if (strlen(selected) + 2u > RM_KV_PATH_MAX) {
        return NULL;
    }
    kv = (rm_kv_t *)calloc(1u, sizeof(*kv));
    if (kv == NULL) {
        return NULL;
    }
    kv->fd = -1;
    kv->dirfd = -1;
    (void)snprintf(kv->path, sizeof(kv->path), "%s", selected);
    if (kv_split_path(selected, dir, sizeof(dir), kv->name,
                      sizeof(kv->name), kv->backup_name,
                      sizeof(kv->backup_name)) != 0) {
        free(kv);
        return NULL;
    }
    kv->dirfd = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (kv->dirfd < 0) {
        free(kv);
        return NULL;
    }

    kv->fd = kv_openat_path(kv->dirfd, kv->name,
                            O_RDWR | O_CREAT, RM_CFG_PARAM_FILE_MODE);
    if (kv->fd < 0) {
        int open_errno = errno;

        if (renameat(kv->dirfd, kv->backup_name, kv->dirfd,
                     kv->name) == 0) {
            kv->fd = kv_openat_path(kv->dirfd, kv->name,
                                    O_RDWR | O_CREAT,
                                    RM_CFG_PARAM_FILE_MODE);
            open_errno = errno;
        }
        /*
         * Golden param_init() tolerates an unwritable store by keeping
         * the handle with fd == -1: every later param_read() and
         * param_write() fails, so the application boots with the
         * compiled-in defaults.  Reproduce that exactly instead of
         * reading through an O_RDONLY descriptor, because a read-only
         * store must not change the visible configuration (the AR9342
         * read-only JFFS2 boot is the reference capture).  ENOENT here
         * means the file does not exist yet on a read-only mount, which
         * is equally survivable.
         */
        if (open_errno == EROFS || open_errno == EACCES ||
            open_errno == EPERM) {
            kv->readonly = 1;
        }
    }
    if (kv->fd < 0 && !kv->readonly) {
        close(kv->dirfd);
        free(kv);
        return NULL;
    }
    if (rm_mutex_init(&kv->mutex) != RM_OK) {
        if (kv->fd >= 0) {
            close(kv->fd);
        }
        close(kv->dirfd);
        free(kv);
        return NULL;
    }
    if (kv_repair_locked(kv) != RM_OK) {
        (void)rm_mutex_destroy(&kv->mutex);
        if (kv->fd >= 0) {
            close(kv->fd);
        }
        close(kv->dirfd);
        free(kv);
        return NULL;
    }
    return kv;
}

void rm_kv_close(rm_kv_t *kv)
{
    if (kv == NULL) {
        return;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->fd >= 0 && !kv->readonly) {
        (void)fsync(kv->fd);
    }
    if (kv->fd >= 0) {
        close(kv->fd);
    }
    kv->fd = -1;
    if (kv->dirfd >= 0) {
        close(kv->dirfd);
        kv->dirfd = -1;
    }
    (void)rm_mutex_unlock(&kv->mutex);
    (void)rm_mutex_destroy(&kv->mutex);
    free(kv);
}

const char *rm_kv_path(const rm_kv_t *kv)
{
    return kv == NULL ? NULL : kv->path;
}

rm_err_t rm_kv_repair(rm_kv_t *kv)
{
    rm_err_t rc;

    if (kv == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    rc = kv_repair_locked(kv);
    (void)rm_mutex_unlock(&kv->mutex);
    return rc;
}

/* Scan for id; returns 1 found, 0 not found, negative rm_err_t. */
static int kv_find_locked(rm_kv_t *kv, uint32_t id, uint32_t *found_off,
                          kv_header_t *found_hdr, uint32_t *file_size)
{
    uint32_t off = 0;
    uint32_t size;
    rm_err_t rc = kv_file_size(kv->fd, &size);

    if (rc != RM_OK) {
        return rc;
    }
    *file_size = size;
    for (;;) {
        kv_header_t hdr;
        int result = kv_read_header(kv->fd, off, &hdr);

        if (result == 0) {
            return 0;
        }
        if (result < 0 || !kv_header_plausible(&hdr, off, size)) {
            return RM_ERR_STATE;
        }
        if (hdr.id == id) {
            *found_off = off;
            *found_hdr = hdr;
            return 1;
        }
        off += hdr.rec_size;
    }
}

static int kv_payload_equal(int fd, uint32_t off, const void *data,
                            uint32_t len)
{
    const uint8_t *expect = (const uint8_t *)data;
    uint8_t buffer[RM_KV_COPY_CHUNK];
    uint32_t done = 0;

    while (done < len) {
        uint32_t chunk = len - done;
        ssize_t nread;

        if (chunk > sizeof(buffer)) {
            chunk = sizeof(buffer);
        }
        do {
            nread = pread(fd, buffer, chunk, (off_t)(off + done));
        } while (nread < 0 && errno == EINTR);
        if (nread != (ssize_t)chunk) {
            return 0;
        }
        if (memcmp(buffer, expect + done, chunk) != 0) {
            return 0;
        }
        done += chunk;
    }
    return 1;
}

static rm_err_t kv_write_payload(int fd, uint32_t off, const void *data,
                                 uint32_t len)
{
    ssize_t nwritten;

    do {
        nwritten = pwrite(fd, data, len, (off_t)off);
    } while (nwritten < 0 && errno == EINTR);
    return nwritten == (ssize_t)len ? RM_OK : RM_ERR_IO;
}

static rm_err_t kv_read_payload(int fd, uint32_t off, void *buf, size_t cap,
                                uint32_t len)
{
    uint32_t copy = (uint32_t)cap < len ? (uint32_t)cap : len;

    if (copy == 0u) {
        return RM_OK;
    }
    do {
        ssize_t nread = pread(fd, buf, copy, (off_t)off);
        if (nread == (ssize_t)copy) {
            return RM_OK;
        }
        if (nread < 0 && errno == EINTR) {
            continue;
        }
        return RM_ERR_IO;
    } while (1);
}

static rm_err_t kv_write_all(int fd, const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;
    size_t done = 0;

    while (done < len) {
        ssize_t nwritten = write(fd, p + done, len - done);

        if (nwritten > 0) {
            done += (size_t)nwritten;
            continue;
        }
        if (nwritten < 0 && errno == EINTR) {
            continue;
        }
        return RM_ERR_IO;
    }
    return RM_OK;
}

static rm_err_t kv_rebuild_locked(rm_kv_t *kv, uint32_t found_off,
                                  const kv_header_t *found_hdr,
                                  const void *data, uint32_t len,
                                  uint32_t file_size)
{
    int tmp_fd;
    rm_err_t rc;
    uint32_t new_size;

    tmp_fd = kv_openat_path(kv->dirfd, kv->backup_name,
                            O_WRONLY | O_CREAT | O_TRUNC,
                            RM_CFG_PARAM_FILE_MODE);
    if (tmp_fd < 0) {
        return RM_ERR_IO;
    }

    rc = kv_copy_range(kv->fd, 0u, found_off, tmp_fd);
    if (rc != RM_OK) {
        close(tmp_fd);
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
        return rc;
    }

    if (len > 0u) {
        uint8_t header[RM_CFG_PARAM_RECORD_SIZE];

        new_size = RM_CFG_PARAM_RECORD_SIZE + len;
        rm_put_be32(header, found_off + new_size);
        rm_put_be32(header + 4u, new_size);
        rm_put_be32(header + 8u, found_hdr->id);
        rc = kv_write_all(tmp_fd, header, sizeof(header));
        if (rc == RM_OK) {
            rc = kv_write_all(tmp_fd, data, len);
        }
        if (rc != RM_OK) {
            close(tmp_fd);
            (void)unlinkat(kv->dirfd, kv->backup_name, 0);
            return rc;
        }
    }

    rc = kv_copy_range(kv->fd, found_hdr->next_off,
                       file_size - found_hdr->next_off, tmp_fd);
    if (rc != RM_OK) {
        close(tmp_fd);
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
        return rc;
    }
    if (fsync(tmp_fd) != 0) {
        close(tmp_fd);
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
        return RM_ERR_IO;
    }
    if (close(tmp_fd) != 0) {
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
        return RM_ERR_IO;
    }

    close(kv->fd);
    if (renameat(kv->dirfd, kv->backup_name, kv->dirfd, kv->name) != 0) {
        kv->fd = kv_openat_path(kv->dirfd, kv->name, O_RDWR, 0);
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
        return RM_ERR_IO;
    }
    (void)kv_sync_parent(kv);
    kv->fd = kv_openat_path(kv->dirfd, kv->name, O_RDWR, 0);
    if (kv->fd < 0) {
        return RM_ERR_IO;
    }
    return kv_repair_locked(kv);
}

ssize_t rm_kv_get(rm_kv_t *kv, uint32_t id, void *buf, size_t cap)
{
    uint32_t found_off = 0;
    uint32_t file_size = 0;
    kv_header_t hdr;
    int found;
    rm_err_t rc;
    uint32_t payload;

    if (kv == NULL || (cap > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->fd < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_NOENT;
    }
    found = kv_find_locked(kv, id, &found_off, &hdr, &file_size);
    if (found <= 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return found == 0 ? RM_ERR_NOENT : found;
    }
    payload = hdr.rec_size - RM_CFG_PARAM_RECORD_SIZE;
    if (buf != NULL && cap > 0u) {
        rc = kv_read_payload(kv->fd, found_off + RM_CFG_PARAM_RECORD_SIZE,
                             buf, cap, payload);
        if (rc != RM_OK) {
            (void)rm_mutex_unlock(&kv->mutex);
            return rc;
        }
    }
    (void)rm_mutex_unlock(&kv->mutex);
    return (ssize_t)payload;
}

typedef struct kv_update {
    uint32_t id;
    const void *data;
    size_t len;
    int applied;
} kv_update_t;

static rm_err_t kv_write_updated(int fd, uint32_t *out, const kv_update_t *u)
{
    uint32_t record = RM_CFG_PARAM_RECORD_SIZE + (uint32_t)u->len;
    uint8_t header[RM_CFG_PARAM_RECORD_SIZE];

    if (*out > UINT32_MAX - record) {
        return RM_ERR_NOSPC;
    }
    rm_put_be32(header, *out + record);
    rm_put_be32(header + 4u, record);
    rm_put_be32(header + 8u, u->id);
    if (kv_write_all(fd, header, sizeof(header)) != RM_OK ||
        kv_write_all(fd, u->data, u->len) != RM_OK) {
        return RM_ERR_IO;
    }
    *out += record;
    return RM_OK;
}

rm_err_t rm_kv_put_pair(rm_kv_t *kv, uint32_t first_id, const void *first,
                         size_t first_len, uint32_t second_id,
                         const void *second, size_t second_len)
{
    kv_update_t updates[] = {{first_id, first, first_len, 0},
                             {second_id, second, second_len, 0}};
    uint32_t size;
    uint32_t off = 0u;
    uint32_t out = 0u;
    int tmp = -1;
    rm_err_t rc = RM_ERR_IO;
    unsigned i;

    if (kv == NULL || first_id == 0u || first_id == second_id ||
        first == NULL || first_len == 0u ||
        (second_id != 0u && (second == NULL || second_len == 0u)) ||
        first_len > UINT32_MAX - RM_CFG_PARAM_RECORD_SIZE ||
        second_len > UINT32_MAX - RM_CFG_PARAM_RECORD_SIZE) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->readonly || kv_file_size(kv->fd, &size) != RM_OK) {
        goto done;
    }
    tmp = kv_openat_path(kv->dirfd, kv->backup_name,
                         O_RDWR | O_CREAT | O_TRUNC, RM_CFG_PARAM_FILE_MODE);
    if (tmp < 0) {
        goto done;
    }
    while (off < size) {
        kv_header_t hdr;
        kv_update_t *update = NULL;

        if (kv_read_header(kv->fd, off, &hdr) != 1 ||
            !kv_header_plausible(&hdr, off, size)) {
            rc = RM_ERR_IO;
            goto done;
        }
        for (i = 0; i < RM_ARRAY_SIZE(updates); i++) {
            if (updates[i].id != 0u && updates[i].id == hdr.id) {
                update = &updates[i];
                break;
            }
        }
        if (update != NULL) {
            rc = kv_write_updated(tmp, &out, update);
            update->applied = 1;
        } else {
            uint8_t header[RM_CFG_PARAM_RECORD_SIZE];

            if (out > UINT32_MAX - hdr.rec_size) {
                rc = RM_ERR_NOSPC;
                goto done;
            }
            rm_put_be32(header, out + hdr.rec_size);
            rm_put_be32(header + 4u, hdr.rec_size);
            rm_put_be32(header + 8u, hdr.id);
            rc = kv_write_all(tmp, header, sizeof(header));
            if (rc == RM_OK) {
                rc = kv_copy_range(kv->fd, off + RM_CFG_PARAM_RECORD_SIZE,
                                   hdr.rec_size - RM_CFG_PARAM_RECORD_SIZE, tmp);
            }
            out += hdr.rec_size;
        }
        if (rc != RM_OK) {
            goto done;
        }
        off += hdr.rec_size;
    }
    for (i = 0; i < RM_ARRAY_SIZE(updates); i++) {
        if (updates[i].id != 0u && !updates[i].applied) {
            rc = kv_write_updated(tmp, &out, &updates[i]);
            if (rc != RM_OK) {
                goto done;
            }
        }
    }
    if (fsync(tmp) != 0 ||
        renameat(kv->dirfd, kv->backup_name, kv->dirfd, kv->name) != 0) {
        rc = RM_ERR_IO;
        goto done;
    }
    (void)close(kv->fd);
    kv->fd = tmp;
    tmp = -1;
    (void)kv_sync_parent(kv);
    rc = RM_OK;

done:
    if (tmp >= 0) {
        (void)close(tmp);
        (void)unlinkat(kv->dirfd, kv->backup_name, 0);
    }
    (void)rm_mutex_unlock(&kv->mutex);
    return rc;
}

rm_err_t rm_kv_put_atomic(rm_kv_t *kv, uint32_t id,
                          const void *data, size_t len)
{
    return rm_kv_put_pair(kv, id, data, len, 0u, NULL, 0u);
}

rm_err_t rm_kv_put(rm_kv_t *kv, uint32_t id, const void *data, size_t len)
{
    uint32_t found_off = 0;
    uint32_t file_size = 0;
    kv_header_t hdr;
    int found;
    rm_err_t rc;

    if (kv == NULL || id == 0u ||
        (len > 0u && data == NULL) ||
        len > UINT32_MAX - RM_CFG_PARAM_RECORD_SIZE) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->readonly) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_IO;
    }
    found = kv_find_locked(kv, id, &found_off, &hdr, &file_size);
    if (found < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return found;
    }

    if (found == 1) {
        uint32_t payload = hdr.rec_size - RM_CFG_PARAM_RECORD_SIZE;

        if ((uint32_t)len == payload) {
            if (payload == 0u) {
                (void)rm_mutex_unlock(&kv->mutex);
                return RM_OK;
            }
            if (kv_payload_equal(kv->fd,
                                 found_off + RM_CFG_PARAM_RECORD_SIZE,
                                 data, payload)) {
                (void)rm_mutex_unlock(&kv->mutex);
                return RM_OK;
            }
            rc = kv_write_payload(kv->fd,
                                  found_off + RM_CFG_PARAM_RECORD_SIZE,
                                  data, payload);
            if (rc == RM_OK) {
                (void)fsync(kv->fd);
            }
            (void)rm_mutex_unlock(&kv->mutex);
            return rc;
        }
        rc = kv_rebuild_locked(kv, found_off, &hdr, data, (uint32_t)len,
                               file_size);
        (void)rm_mutex_unlock(&kv->mutex);
        return rc;
    }

    if (len == 0u) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_OK;
    }

    {
        uint32_t new_size = RM_CFG_PARAM_RECORD_SIZE + (uint32_t)len;
        uint32_t new_next;

        if (file_size > UINT32_MAX - new_size) {
            (void)rm_mutex_unlock(&kv->mutex);
            return RM_ERR_NOSPC;
        }
        new_next = file_size + new_size;
        rc = kv_write_header(kv->fd, file_size, new_next, new_size, id);
        if (rc == RM_OK) {
            rc = kv_write_payload(kv->fd,
                                  file_size + RM_CFG_PARAM_RECORD_SIZE,
                                  data, (uint32_t)len);
        }
        if (rc == RM_OK) {
            (void)fsync(kv->fd);
        }
    }
    (void)rm_mutex_unlock(&kv->mutex);
    return rc;
}

rm_err_t rm_kv_remove(rm_kv_t *kv, uint32_t id)
{
    return rm_kv_put(kv, id, NULL, 0u);
}

rm_err_t rm_kv_clear(rm_kv_t *kv)
{
    int fd;

    if (kv == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->readonly || kv->fd < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_IO;
    }
    if (ftruncate(kv->fd, 0) != 0 || lseek(kv->fd, 0, SEEK_SET) < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_IO;
    }
    (void)fsync(kv->fd);
    fd = kv_openat_path(kv->dirfd, kv->backup_name, O_RDWR | O_CREAT,
                        RM_CFG_PARAM_FILE_MODE);
    if (fd >= 0) {
        if (ftruncate(fd, 0) != 0) {
            close(fd);
            (void)rm_mutex_unlock(&kv->mutex);
            return RM_ERR_IO;
        }
        close(fd);
    }
    (void)rm_mutex_unlock(&kv->mutex);
    return RM_OK;
}

rm_err_t rm_kv_count(rm_kv_t *kv, size_t *count)
{
    uint32_t off = 0;
    uint32_t file_size;
    rm_err_t rc;
    size_t total = 0;

    if (kv == NULL || count == NULL) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->fd < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_NOENT;
    }
    rc = kv_file_size(kv->fd, &file_size);
    if (rc != RM_OK) {
        (void)rm_mutex_unlock(&kv->mutex);
        return rc;
    }
    for (;;) {
        kv_header_t hdr;
        int result = kv_read_header(kv->fd, off, &hdr);

        if (result == 0) {
            break;
        }
        if (result < 0 || !kv_header_plausible(&hdr, off, file_size)) {
            (void)rm_mutex_unlock(&kv->mutex);
            return RM_ERR_STATE;
        }
        total++;
        off += hdr.rec_size;
    }
    (void)rm_mutex_unlock(&kv->mutex);
    *count = total;
    return RM_OK;
}

rm_err_t rm_kv_iter_next(rm_kv_iter_t *iter, uint32_t *id, void *buf,
                         size_t cap, size_t *len)
{
    rm_kv_t *kv;
    kv_header_t hdr;
    uint32_t file_size;
    uint32_t payload;
    int result;
    rm_err_t rc;

    if (iter == NULL || iter->kv == NULL || id == NULL || len == NULL ||
        (cap > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    kv = iter->kv;
    (void)rm_mutex_lock(&kv->mutex);
    if (kv->fd < 0) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_NOENT;
    }
    rc = kv_file_size(kv->fd, &file_size);
    if (rc != RM_OK) {
        (void)rm_mutex_unlock(&kv->mutex);
        return rc;
    }
    if (iter->off >= file_size) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_NOENT;
    }
    result = kv_read_header(kv->fd, iter->off, &hdr);
    if (result != 1 || !kv_header_plausible(&hdr, iter->off, file_size)) {
        (void)rm_mutex_unlock(&kv->mutex);
        return RM_ERR_STATE;
    }
    payload = hdr.rec_size - RM_CFG_PARAM_RECORD_SIZE;
    if (buf != NULL && cap > 0u) {
        rc = kv_read_payload(kv->fd,
                             iter->off + RM_CFG_PARAM_RECORD_SIZE,
                             buf, cap, payload);
        if (rc != RM_OK) {
            (void)rm_mutex_unlock(&kv->mutex);
            return rc;
        }
    }
    *id = hdr.id;
    *len = payload;
    iter->off += hdr.rec_size;
    (void)rm_mutex_unlock(&kv->mutex);
    return RM_OK;
}

rm_err_t rm_kv_iter_first(rm_kv_t *kv, rm_kv_iter_t *iter, uint32_t *id,
                          void *buf, size_t cap, size_t *len)
{
    if (kv == NULL || iter == NULL) {
        return RM_ERR_PARAM;
    }
    iter->kv = kv;
    iter->off = 0u;
    return rm_kv_iter_next(iter, id, buf, cap, len);
}
