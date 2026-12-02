/*
 * RM MC02 v2 - thread-safe byte ring buffer.
 */
#include "rm/core/ringbuf.h"

#include <stdlib.h>
#include <string.h>

#include "rm/osal/osal.h"

struct rm_ringbuf {
    uint8_t *buffer;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t used;
    rm_mutex_t mutex;
};

static size_t ring_copy_out(const rm_ringbuf_t *rb, size_t offset, void *out,
                            size_t count)
{
    const uint8_t *dst = rb->buffer;
    size_t pos = (rb->head + offset) % rb->capacity;
    size_t first = rb->capacity - pos;

    if (first > count) {
        first = count;
    }
    memcpy(out, dst + pos, first);
    if (count > first) {
        memcpy((uint8_t *)out + first, dst, count - first);
    }
    return count;
}

static size_t ring_copy_in(rm_ringbuf_t *rb, const void *data, size_t count)
{
    const uint8_t *src = (const uint8_t *)data;
    size_t first = rb->capacity - rb->tail;

    if (first > count) {
        first = count;
    }
    memcpy(rb->buffer + rb->tail, src, first);
    if (count > first) {
        memcpy(rb->buffer, src + first, count - first);
    }
    rb->tail = (rb->tail + count) % rb->capacity;
    rb->used += count;
    return count;
}

rm_ringbuf_t *rm_ringbuf_create(size_t capacity)
{
    rm_ringbuf_t *rb;

    if (capacity == 0u) {
        return NULL;
    }
    rb = (rm_ringbuf_t *)calloc(1u, sizeof(*rb));
    if (rb == NULL) {
        return NULL;
    }
    rb->buffer = (uint8_t *)malloc(capacity);
    if (rb->buffer == NULL) {
        free(rb);
        return NULL;
    }
    rb->capacity = capacity;
    if (rm_mutex_init(&rb->mutex) != RM_OK) {
        free(rb->buffer);
        free(rb);
        return NULL;
    }
    return rb;
}

void rm_ringbuf_destroy(rm_ringbuf_t *rb)
{
    if (rb == NULL) {
        return;
    }
    (void)rm_mutex_destroy(&rb->mutex);
    free(rb->buffer);
    free(rb);
}

size_t rm_ringbuf_write(rm_ringbuf_t *rb, const void *data, size_t count)
{
    size_t space;
    size_t accepted;

    if (rb == NULL || data == NULL || count == 0u) {
        return 0u;
    }
    (void)rm_mutex_lock(&rb->mutex);
    space = rb->capacity - rb->used;
    accepted = count < space ? count : space;
    if (accepted > 0u) {
        (void)ring_copy_in(rb, data, accepted);
    }
    (void)rm_mutex_unlock(&rb->mutex);
    return accepted;
}

size_t rm_ringbuf_read(rm_ringbuf_t *rb, void *out, size_t count)
{
    size_t available;
    size_t taken;

    if (rb == NULL || out == NULL || count == 0u) {
        return 0u;
    }
    (void)rm_mutex_lock(&rb->mutex);
    available = rb->used;
    taken = count < available ? count : available;
    if (taken > 0u) {
        (void)ring_copy_out(rb, 0u, out, taken);
        rb->head = (rb->head + taken) % rb->capacity;
        rb->used -= taken;
    }
    (void)rm_mutex_unlock(&rb->mutex);
    return taken;
}

size_t rm_ringbuf_peek(rm_ringbuf_t *rb, void *out, size_t count)
{
    size_t available;
    size_t copied;

    if (rb == NULL || out == NULL || count == 0u) {
        return 0u;
    }
    (void)rm_mutex_lock(&rb->mutex);
    available = rb->used;
    copied = count < available ? count : available;
    if (copied > 0u) {
        (void)ring_copy_out(rb, 0u, out, copied);
    }
    (void)rm_mutex_unlock(&rb->mutex);
    return copied;
}

rm_err_t rm_ringbuf_write_exact(rm_ringbuf_t *rb, const void *data,
                                size_t count)
{
    if (rb == NULL || (count > 0u && data == NULL)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&rb->mutex);
    if (count > rb->capacity - rb->used) {
        (void)rm_mutex_unlock(&rb->mutex);
        return RM_ERR_NOSPC;
    }
    if (count > 0u) {
        (void)ring_copy_in(rb, data, count);
    }
    (void)rm_mutex_unlock(&rb->mutex);
    return RM_OK;
}

rm_err_t rm_ringbuf_read_exact(rm_ringbuf_t *rb, void *out, size_t count)
{
    if (rb == NULL || (count > 0u && out == NULL)) {
        return RM_ERR_PARAM;
    }
    (void)rm_mutex_lock(&rb->mutex);
    if (count > rb->used) {
        (void)rm_mutex_unlock(&rb->mutex);
        return RM_ERR_AGAIN;
    }
    if (count > 0u) {
        (void)ring_copy_out(rb, 0u, out, count);
        rb->head = (rb->head + count) % rb->capacity;
        rb->used -= count;
    }
    (void)rm_mutex_unlock(&rb->mutex);
    return RM_OK;
}

size_t rm_ringbuf_available(rm_ringbuf_t *rb)
{
    size_t value;

    if (rb == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&rb->mutex);
    value = rb->used;
    (void)rm_mutex_unlock(&rb->mutex);
    return value;
}

size_t rm_ringbuf_space(rm_ringbuf_t *rb)
{
    size_t value;

    if (rb == NULL) {
        return 0u;
    }
    (void)rm_mutex_lock(&rb->mutex);
    value = rb->capacity - rb->used;
    (void)rm_mutex_unlock(&rb->mutex);
    return value;
}

size_t rm_ringbuf_capacity(const rm_ringbuf_t *rb)
{
    return rb == NULL ? 0u : rb->capacity;
}

void rm_ringbuf_clear(rm_ringbuf_t *rb)
{
    if (rb == NULL) {
        return;
    }
    (void)rm_mutex_lock(&rb->mutex);
    rb->head = 0u;
    rb->tail = 0u;
    rb->used = 0u;
    (void)rm_mutex_unlock(&rb->mutex);
}
