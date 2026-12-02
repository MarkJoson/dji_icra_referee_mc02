/*
 * RM MC02 v2 - thread-safe byte ring buffer.
 *
 * Replaces the golden app's fifo_s_* / fifo_* byte queues.  Backed by a
 * linear heap buffer; head/tail indices wrap.  Every operation locks an
 * internal mutex and returns a byte count (partial transfers allowed).
 */
#ifndef RM_CORE_RINGBUF_H
#define RM_CORE_RINGBUF_H

#include <stddef.h>

#include "rm/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rm_ringbuf rm_ringbuf_t;

/* capacity must be > 0. */
rm_ringbuf_t *rm_ringbuf_create(size_t capacity);
void rm_ringbuf_destroy(rm_ringbuf_t *rb);

/* Append up to count bytes; returns the number accepted. */
size_t rm_ringbuf_write(rm_ringbuf_t *rb, const void *data, size_t count);

/* Remove up to count bytes; returns the number copied out. */
size_t rm_ringbuf_read(rm_ringbuf_t *rb, void *out, size_t count);

/* Copy without removing; returns the number copied out. */
size_t rm_ringbuf_peek(rm_ringbuf_t *rb, void *out, size_t count);

/* All-or-nothing variants.  Return RM_OK or RM_ERR_NOSPC/RM_ERR_AGAIN. */
rm_err_t rm_ringbuf_write_exact(rm_ringbuf_t *rb, const void *data,
                                size_t count);
rm_err_t rm_ringbuf_read_exact(rm_ringbuf_t *rb, void *out, size_t count);

/* Current occupancy / free space / configured capacity in bytes. */
size_t rm_ringbuf_available(rm_ringbuf_t *rb);
size_t rm_ringbuf_space(rm_ringbuf_t *rb);
size_t rm_ringbuf_capacity(const rm_ringbuf_t *rb);

/* Discard all buffered bytes. */
void rm_ringbuf_clear(rm_ringbuf_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* RM_CORE_RINGBUF_H */
