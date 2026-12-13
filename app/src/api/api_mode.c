#include "rm/api/api_mode.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "rm/config.h"
#include "rm/core/log.h"

#ifdef RM_ENABLE_HTTP_API
static int api_enabled;
#endif

int rm_api_mode_enabled(void)
{
#ifdef RM_ENABLE_HTTP_API
    return __atomic_load_n(&api_enabled, __ATOMIC_ACQUIRE);
#else
    return 0;
#endif
}

void rm_api_mode_set_enabled(int enabled)
{
#ifdef RM_ENABLE_HTTP_API
    __atomic_store_n(&api_enabled, !!enabled, __ATOMIC_RELEASE);
#else
    RM_UNUSED(enabled);
#endif
}

void rm_api_mode_load_config(void)
{
#ifdef RM_ENABLE_HTTP_API
    int fd = open(RM_CFG_HTTP_API_MODE_PATH, O_RDONLY | O_CLOEXEC);
    char text[3];
    ssize_t len;
    int valid;

    rm_api_mode_set_enabled(0);
    if (fd < 0) {
        if (errno == ENOENT) {
            rm_api_mode_set_enabled(1);
        } else {
            rm_log_warn("API: cannot read mode file");
        }
        return;
    }
    len = read(fd, text, sizeof(text));
    (void)close(fd);
    valid = (len == 1 || (len == 2 && text[1] == '\n')) &&
            (text[0] == '0' || text[0] == '1');
    if (!valid) {
        rm_log_warn("API: invalid mode file");
        return;
    }
    rm_api_mode_set_enabled(text[0] == '1');
#endif
}

rm_err_t rm_api_mode_save_config(int enabled)
{
#ifdef RM_ENABLE_HTTP_API
    char temp[] = RM_CFG_HTTP_API_MODE_PATH ".XXXXXX";
    int dir = open(RM_CFG_DIR_CONFIG, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int fd;
    int written;

    if (dir < 0) {
        return RM_ERR_IO;
    }
    fd = mkstemp(temp);
    if (fd < 0) {
        (void)close(dir);
        return RM_ERR_IO;
    }
    written = write(fd, enabled ? "1\n" : "0\n", 2) == 2 && fsync(fd) == 0;
    if (close(fd) != 0) {
        written = 0;
    }
    if (written && rename(temp, RM_CFG_HTTP_API_MODE_PATH) == 0) {
        if (fsync(dir) != 0) {
            rm_log_warn("API: mode renamed but directory sync failed");
        }
        (void)close(dir);
        return RM_OK;
    }
    (void)unlink(temp);
    (void)close(dir);
    return RM_ERR_IO;
#else
    RM_UNUSED(enabled);
    return RM_ERR_NOTSUP;
#endif
}
