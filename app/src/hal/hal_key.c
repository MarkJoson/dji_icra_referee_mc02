/*
 * RM MC02 v2 - generic GPIO key debounce state machine.
 *
 * Reproduces key_init()/key_deinit()/key_read()/key_read_raw() and the
 * key_scan() state machine from cluster_05_ui_pages.c.  Key 0..3 map to
 * GPIO 11, 12, 14, 16 and each event byte is packed little-endian into
 * the returned uint32 (key0 in bits 0..7 ... key3 in bits 24..31).
 */
#include "rm/hal/hal.h"

/* Order used by key_read()/key_scan(). */
static const unsigned k_key_pins[RM_CFG_GPIO_KEY_COUNT] = {
    RM_CFG_GPIO_KEY0_PIN,
    RM_CFG_GPIO_KEY1_PIN,
    RM_CFG_GPIO_KEY2_PIN,
    RM_CFG_GPIO_KEY3_PIN
};

/* Order used by key_init()/key_deinit() in the golden app. */
static const unsigned k_key_init_order[RM_CFG_GPIO_KEY_COUNT] = {
    14u, 16u, 11u, 12u
};

static uint8_t key_scan(rm_hal_t *hal, unsigned index, unsigned pin)
{
    uint8_t *state;
    uint8_t *counter;
    uint8_t *pressed_flag;
    int level;
    int is_pressed;

    if (index >= RM_CFG_GPIO_KEY_COUNT) {
        return 0u;
    }
    state = &hal->key_state.debounce[index];
    counter = &hal->key_state.counter[index];
    pressed_flag = &hal->key_state.pressed[index];

    level = hal->ops->gpio_read(hal, pin);
    is_pressed = (level == 0);

    switch (*state) {
    case 0u:
        if (is_pressed) {
            *state = 1u;
        }
        break;
    case 1u:
        if (is_pressed) {
            *state = 2u;
            *counter = 0u;
        }
        break;
    case 2u:
        if (!is_pressed) {
            *state = 0u;
            if (*pressed_flag == 0u) {
                return RM_CFG_KEY_EV_RELEASE;
            }
            *pressed_flag = 0u;
            return RM_CFG_KEY_EV_LONG_RELEASE;
        } else {
            uint8_t event = 0u;

            if (*counter == 0u) {
                *pressed_flag = 1u;
                event = RM_CFG_KEY_EV_SHORT;
            }
            *counter = (uint8_t)(*counter + 1u);
            if (*counter < RM_CFG_KEY_LONG_PRESS_TICKS) {
                return event;
            }
            *state = 3u;
            *pressed_flag = 0u;
            return RM_CFG_KEY_EV_HOLD;
        }
    case 3u:
        if (!is_pressed) {
            *state = 0u;
            return RM_CFG_KEY_EV_LONG;
        }
        *counter = (uint8_t)(*counter + 1u);
        if (*counter < RM_CFG_KEY_REPEAT_TICKS) {
            return 0u;
        }
        *state = 4u;
        *pressed_flag = 0u;
        return RM_CFG_KEY_EV_HOLD;
    case 4u:
        if (!is_pressed) {
            *state = 0u;
            return RM_CFG_KEY_EV_LONG;
        }
        *counter = (uint8_t)(*counter + 1u);
        if (*counter < RM_CFG_KEY_REPEAT2_TICKS) {
            return 0u;
        }
        *pressed_flag = 0u;
        return RM_CFG_KEY_EV_HOLD;
    default:
        *state = 0u;
        break;
    }
    return 0u;
}

rm_err_t rm_hal_key_init(rm_hal_t *hal)
{
    unsigned i;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    for (i = 0; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        (void)hal->ops->gpio_export(hal, k_key_init_order[i]);
    }
    for (i = 0; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        (void)hal->ops->gpio_direction(hal, k_key_init_order[i], 0);
    }
    for (i = 0; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        hal->key_state.debounce[i] = 0u;
        hal->key_state.counter[i] = 0u;
        hal->key_state.pressed[i] = 0u;
    }
    return RM_OK;
}

rm_err_t rm_hal_key_deinit(rm_hal_t *hal)
{
    unsigned i;

    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    for (i = 0; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        (void)hal->ops->gpio_unexport(hal, k_key_init_order[i]);
    }
    return RM_OK;
}

int rm_hal_key_read_raw(rm_hal_t *hal, unsigned pin)
{
    if (hal == NULL) {
        return RM_ERR_PARAM;
    }
    return hal->ops->gpio_read(hal, pin);
}

uint32_t rm_hal_key_read(rm_hal_t *hal)
{
    uint32_t result = 0u;
    unsigned i;

    if (hal == NULL) {
        return 0u;
    }
    for (i = 0; i < RM_CFG_GPIO_KEY_COUNT; i++) {
        uint32_t event = key_scan(hal, i, k_key_pins[i]);

        result |= event << (i * 8u);
    }
    return result;
}
