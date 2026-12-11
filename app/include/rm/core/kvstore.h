/*
 * RM MC02 v2 - compatible persistent parameter store.
 *
 * On-disk format (native big-endian on the MC02 MIPS target, exactly as
 * written by the golden param_write()/param_repair_index()):
 *
 *   record := header[12] payload[rec_size - 12]
 *   header := u32be next_off;    // absolute offset == record_start + rec_size
 *             u32be rec_size;    // 12 + payload length
 *             u32be id;          // non-zero key
 *
 * There is no file header, magic or checksum.  Records are packed
 * back-to-back starting at offset 0.  param_repair_index() rewrites
 * next_off as record_start + rec_size while walking the file.
 *
 * Writes that change a record's size are performed by rebuilding the file
 * through "<path>~" (fsync + atomic rename), followed by an index repair.
 * Opening falls back to "<path>~" exactly like param_init().
 */
#ifndef RM_CORE_KVSTORE_H
#define RM_CORE_KVSTORE_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "rm/config.h"
#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_kv rm_kv_t;

/* path == NULL selects RM_CFG_PATH_PARAM.  Returns NULL on failure. */
rm_kv_t *rm_kv_open(const char *path);
void rm_kv_close(rm_kv_t *kv);

const char *rm_kv_path(const rm_kv_t *kv);

/* Rewrite every record's next_off to record_start + rec_size. */
rm_err_t rm_kv_repair(rm_kv_t *kv);

/*
 * Look up id.  Returns the full payload length (>= 0) when found, or
 * RM_ERR_NOENT.  Up to cap bytes are copied to buf; buf may be NULL when
 * cap is 0.  The length is reported even when it exceeds cap.
 */
ssize_t rm_kv_get(rm_kv_t *kv, uint32_t id, void *buf, size_t cap);

/* Insert, update or (when len == 0) delete a record.  id must be non-zero. */
rm_err_t rm_kv_put_pair(rm_kv_t *kv, uint32_t first_id, const void *first,
                         size_t first_len, uint32_t second_id,
                         const void *second, size_t second_len);
rm_err_t rm_kv_put_atomic(rm_kv_t *kv, uint32_t id, const void *data, size_t len);
rm_err_t rm_kv_put(rm_kv_t *kv, uint32_t id, const void *data, size_t len);

/* Equivalent to rm_kv_put(kv, id, NULL, 0). */
rm_err_t rm_kv_remove(rm_kv_t *kv, uint32_t id);

/* Truncate the store and its "<path>~" backup (param_dalete_all). */
rm_err_t rm_kv_clear(rm_kv_t *kv);

/* Number of live records. */
rm_err_t rm_kv_count(rm_kv_t *kv, size_t *count);

/*
 * Snapshot iteration helpers.  Each call re-validates the header it reads;
 * concurrent writers may cause RM_ERR_STATE to be returned.  Iteration is
 * intended for diagnostics/preview use.
 */
typedef struct rm_kv_iter {
    rm_kv_t *kv;
    uint32_t off;
} rm_kv_iter_t;

rm_err_t rm_kv_iter_first(rm_kv_t *kv, rm_kv_iter_t *iter, uint32_t *id,
                          void *buf, size_t cap, size_t *len);
rm_err_t rm_kv_iter_next(rm_kv_iter_t *iter, uint32_t *id, void *buf,
                         size_t cap, size_t *len);

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_KVSTORE_H */
