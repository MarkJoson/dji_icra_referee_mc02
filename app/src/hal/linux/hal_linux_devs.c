/*
 * RM MC02 v2 - Linux HAL device nodes: OLED, ATSHA204A, IR, sysfs GPIO.
 */
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "hal_linux_internal.h"
#include "rm/osal/osal.h"

/* ------------------------------------------------------------------ */
/* OLED                                                                */
/* ------------------------------------------------------------------ */

rm_err_t rm_linux_oled_open(rm_hal_t *hal, rm_hal_oled_t **out)
{
    rm_hal_oled_t *oled;

    RM_UNUSED(hal);
    if (out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    oled = (rm_hal_oled_t *)calloc(1u, sizeof(*oled));
    if (oled == NULL) {
        return RM_ERR_NOMEM;
    }
    oled->fd = open(RM_CFG_PATH_OLED, O_RDWR);
    if (oled->fd < 0) {
        free(oled);
        return RM_ERR_IO;
    }
    *out = oled;
    return RM_OK;
}

rm_err_t rm_linux_oled_write_frame(rm_hal_oled_t *oled,
                                   const uint8_t frame[RM_CFG_OLED_FRAME_SIZE])
{
    ssize_t nwritten;

    if (oled == NULL || frame == NULL) {
        return RM_ERR_PARAM;
    }
    do {
        nwritten = write(oled->fd, frame, RM_CFG_OLED_FRAME_SIZE);
    } while (nwritten < 0 && errno == EINTR);
    return nwritten == (ssize_t)RM_CFG_OLED_FRAME_SIZE ? RM_OK : RM_ERR_IO;
}

rm_err_t rm_linux_oled_read_frame(rm_hal_oled_t *oled,
                                  uint8_t frame[RM_CFG_OLED_FRAME_SIZE])
{
    ssize_t nread;

    if (oled == NULL || frame == NULL) {
        return RM_ERR_PARAM;
    }
    do {
        nread = read(oled->fd, frame, RM_CFG_OLED_FRAME_SIZE);
    } while (nread < 0 && errno == EINTR);
    if (nread < 0) {
        return RM_ERR_IO;
    }
    if ((size_t)nread < RM_CFG_OLED_FRAME_SIZE) {
        memset(frame + nread, 0, RM_CFG_OLED_FRAME_SIZE - (size_t)nread);
    }
    return RM_OK;
}

rm_err_t rm_linux_oled_ioctl(rm_hal_oled_t *oled, uint32_t cmd)
{
    if (oled == NULL) {
        return RM_ERR_PARAM;
    }
    if (ioctl(oled->fd, cmd, 0) < 0) {
        return RM_ERR_IO;
    }
    return RM_OK;
}

rm_err_t rm_linux_oled_close(rm_hal_oled_t *oled)
{
    int rc;

    if (oled == NULL) {
        return RM_ERR_PARAM;
    }
    rc = close(oled->fd);
    free(oled);
    return rc == 0 ? RM_OK : RM_ERR_IO;
}

/* Golden oled_enable()/oled_disable(): a short-lived device handle. */
static rm_err_t rm_linux_oled_set_enable(uint32_t cmd)
{
    int fd;
    int rc;

    fd = open(RM_CFG_PATH_OLED, O_RDWR);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    rc = ioctl(fd, cmd, 0);
    (void)close(fd);
    return rc < 0 ? RM_ERR_IO : RM_OK;
}

rm_err_t rm_linux_oled_enable(rm_hal_t *hal)
{
    RM_UNUSED(hal);
    return rm_linux_oled_set_enable(RM_OLED_IOCTL_CS_ON);
}

rm_err_t rm_linux_oled_disable(rm_hal_t *hal)
{
    RM_UNUSED(hal);
    return rm_linux_oled_set_enable(RM_OLED_IOCTL_CS_OFF);
}

/* ------------------------------------------------------------------ */
/* ATSHA204A                                                           */
/* ------------------------------------------------------------------ */

rm_err_t rm_linux_atsha_open(rm_hal_t *hal, rm_hal_atsha_t **out)
{
    rm_hal_atsha_t *atsha;

    RM_UNUSED(hal);
    if (out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    atsha = (rm_hal_atsha_t *)calloc(1u, sizeof(*atsha));
    if (atsha == NULL) {
        return RM_ERR_NOMEM;
    }
    atsha->fd = open(RM_CFG_PATH_ATSHA, O_RDWR);
    if (atsha->fd < 0) {
        free(atsha);
        return RM_ERR_IO;
    }
    *out = atsha;
    return RM_OK;
}

rm_err_t rm_linux_atsha_wake(rm_hal_atsha_t *atsha)
{
    if (atsha == NULL) {
        return RM_ERR_PARAM;
    }
    /* Pulse SDA low; the caller (atca transport) reads the wake token. */
    if (ioctl(atsha->fd, (unsigned long)RM_CFG_ATSHA_IOCTL_WAKE, 0) < 0) {
        return RM_ERR_IO;
    }
    rm_sleep_ms(RM_CFG_ATSHA_WAKE_DELAY_MS);
    return RM_OK;
}

ssize_t rm_linux_atsha_read(rm_hal_atsha_t *atsha, void *buf, size_t len)
{
    if (atsha == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return read(atsha->fd, buf, len);
}

ssize_t rm_linux_atsha_write(rm_hal_atsha_t *atsha, const void *buf,
                             size_t len)
{
    if (atsha == NULL || (len > 0u && buf == NULL)) {
        return RM_ERR_PARAM;
    }
    return write(atsha->fd, buf, len);
}

rm_err_t rm_linux_atsha_close(rm_hal_atsha_t *atsha)
{
    int rc;

    if (atsha == NULL) {
        return RM_ERR_PARAM;
    }
    rc = close(atsha->fd);
    free(atsha);
    return rc == 0 ? RM_OK : RM_ERR_IO;
}

/* ------------------------------------------------------------------ */
/* IR                                                                  */
/* ------------------------------------------------------------------ */

rm_err_t rm_linux_ir_open(rm_hal_t *hal, rm_hal_ir_t **out)
{
    rm_hal_ir_t *ir;

    RM_UNUSED(hal);
    if (out == NULL) {
        return RM_ERR_PARAM;
    }
    *out = NULL;
    ir = (rm_hal_ir_t *)calloc(1u, sizeof(*ir));
    if (ir == NULL) {
        return RM_ERR_NOMEM;
    }
    ir->fd = open(RM_CFG_PATH_IR, O_RDWR);
    if (ir->fd < 0) {
        free(ir);
        return RM_ERR_IO;
    }
    *out = ir;
    return RM_OK;
}

rm_err_t rm_linux_ir_start(rm_hal_ir_t *ir)
{
    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    if (ioctl(ir->fd, (unsigned long)RM_CFG_IR_IOCTL_START, 0) < 0) {
        return RM_ERR_IO;
    }
    ir->running = 1;
    return RM_OK;
}

rm_err_t rm_linux_ir_stop(rm_hal_ir_t *ir)
{
    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    if (ioctl(ir->fd, (unsigned long)RM_CFG_IR_IOCTL_STOP, 0) < 0) {
        return RM_ERR_IO;
    }
    ir->running = 0;
    return RM_OK;
}

ssize_t rm_linux_ir_read(rm_hal_ir_t *ir, void *record, size_t len)
{
    struct pollfd pfd;
    int poll_rc;

    if (ir == NULL || (len > 0u && record == NULL)) {
        return RM_ERR_PARAM;
    }
    /*
     * The real rm_ir_driver.ko is a char device without .poll, so the
     * kernel reports DEFAULT_POLLMASK and read() never blocks.  The QEMU
     * harness backs /dev/rm_gpio_ir with a FIFO, where read() blocks
     * forever while empty.  A zero-timeout POLLIN probe keeps both
     * backends non-blocking so the housekeeping loop never stalls
     * before IR data exists.
     */
    pfd.fd = ir->fd;
    pfd.events = POLLIN;
    pfd.revents = 0;
    do {
        poll_rc = poll(&pfd, 1, 0);
    } while (poll_rc < 0 && errno == EINTR);
    if (poll_rc == 0) {
        return 0;
    }
    if (poll_rc < 0) {
        return -1;
    }
    if ((pfd.revents & (POLLIN | POLLHUP | POLLERR)) == 0) {
        return 0;
    }
    return read(ir->fd, record, len);
}

rm_err_t rm_linux_ir_close(rm_hal_ir_t *ir)
{
    int rc;

    if (ir == NULL) {
        return RM_ERR_PARAM;
    }
    rc = close(ir->fd);
    free(ir);
    return rc == 0 ? RM_OK : RM_ERR_IO;
}

/* ------------------------------------------------------------------ */
/* GPIO (sysfs)                                                        */
/* ------------------------------------------------------------------ */

static const char *const k_edge_names[4] = {
    "none", "rising", "falling", "both"
};

static rm_err_t gpio_write_file(const char *path, const char *text)
{
    int fd;
    size_t length = strlen(text);
    ssize_t nwritten;

    fd = open(path, O_WRONLY);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    do {
        nwritten = write(fd, text, length);
    } while (nwritten < 0 && errno == EINTR);
    close(fd);
    return nwritten == (ssize_t)length ? RM_OK : RM_ERR_IO;
}

static void gpio_pin_path(char *buf, size_t cap, unsigned pin,
                          const char *leaf)
{
    (void)snprintf(buf, cap, "%s/gpio%u/%s", RM_CFG_PATH_GPIO_ROOT, pin, leaf);
}

rm_err_t rm_linux_gpio_export(rm_hal_t *hal, unsigned pin)
{
    char text[16];

    RM_UNUSED(hal);
    (void)snprintf(text, sizeof(text), "%u", pin);
    return gpio_write_file(RM_CFG_PATH_GPIO_ROOT "/export", text);
}

rm_err_t rm_linux_gpio_unexport(rm_hal_t *hal, unsigned pin)
{
    char text[16];

    RM_UNUSED(hal);
    (void)snprintf(text, sizeof(text), "%u", pin);
    return gpio_write_file(RM_CFG_PATH_GPIO_ROOT "/unexport", text);
}

rm_err_t rm_linux_gpio_direction(rm_hal_t *hal, unsigned pin, int out)
{
    char path[64];

    RM_UNUSED(hal);
    gpio_pin_path(path, sizeof(path), pin, "direction");
    return gpio_write_file(path, out ? "out" : "in");
}

rm_err_t rm_linux_gpio_write(rm_hal_t *hal, unsigned pin, int value)
{
    char path[64];

    RM_UNUSED(hal);
    gpio_pin_path(path, sizeof(path), pin, "value");
    return gpio_write_file(path, value ? "1" : "0");
}

int rm_linux_gpio_read(rm_hal_t *hal, unsigned pin)
{
    char path[64];
    char value[8];
    ssize_t nread;
    int fd;

    RM_UNUSED(hal);
    gpio_pin_path(path, sizeof(path), pin, "value");
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        return RM_ERR_IO;
    }
    memset(value, 0, sizeof(value));
    do {
        nread = read(fd, value, 3u);
    } while (nread < 0 && errno == EINTR);
    close(fd);
    if (nread <= 0) {
        return RM_ERR_IO;
    }
    return atoi(value);
}

rm_err_t rm_linux_gpio_edge(rm_hal_t *hal, unsigned pin, int mode)
{
    char path[64];

    RM_UNUSED(hal);
    if (mode < 0 || mode > 3) {
        return RM_ERR_PARAM;
    }
    gpio_pin_path(path, sizeof(path), pin, "edge");
    return gpio_write_file(path, k_edge_names[mode]);
}
