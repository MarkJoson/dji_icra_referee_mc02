/*
 * RM MC02 v2 - module index bits for the 64-bit module masks.
 *
 * The firmware tracks installed/online/in-use/vital modules as bit i of a
 * uint64 mask, where i is the module index of rm_module_name_str() /
 * rm_transform_idx_to_module_type() (sysparam.c):
 *
 *   0      LightInd   main board light indicator
 *   1..10  Armor0-9   armour plates            (wire module type 0x02)
 *   11..13 SpeedMon0-2 speed monitors           (wire module type 0x03)
 *   14     RFID       RFID reader               (wire module type 0x04)
 *   15     Camera     camera / VTM              (wire module type 0x06)
 *   16     Locator    locator                   (wire module type 0x0e)
 *   17     PowerMgr   power manager             (wire module type 0x0f)
 *   18     CapMgr     capacitor manager         (wire module type 0x10)
 *   19..25 ExtA0-6    extension A modules       (wire module type 0x20)
 *   26..28 ExtB0-2    extension B modules       (wire module type 0x21)
 *   29..31 ExtC0-2    extension C modules       (wire module type 0x22)
 *   32     Server     referee server            (wire module type 0x80)
 *
 * Consumed by robot_cfg (vital mask), game_state (online/in-use/offline
 * masks) and light_mgr (offline-effect selection).
 */
#ifndef RM_DOMAIN_MODULE_BITS_H
#define RM_DOMAIN_MODULE_BITS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RM_MOD_BIT(idx) (1ull << (idx))

/*
 * Wire module types: the sender/receiver module-type byte carried in the
 * protocol header, mapped to module indices by
 * rm_transform_idx_to_module_type() (sysparam.c).
 */
#define RM_WIRE_MOD_ARMOR      0x02u
#define RM_WIRE_MOD_SPEEDMON   0x03u
#define RM_WIRE_MOD_RFID       0x04u
#define RM_WIRE_MOD_LIGHT_IND  0x05u
#define RM_WIRE_MOD_CAMERA     0x06u
#define RM_WIRE_MOD_LOCATOR    0x0eu
#define RM_WIRE_MOD_POWERMGR   0x0fu
#define RM_WIRE_MOD_CAPMGR     0x10u
#define RM_WIRE_MOD_EXT_A      0x20u
#define RM_WIRE_MOD_EXT_B      0x21u
#define RM_WIRE_MOD_EXT_C      0x22u
#define RM_WIRE_MOD_SERVER     0x80u

/* Module index bounds (see table above). */
#define RM_MODULE_LIGHT_IDX    0u
#define RM_MODULE_ARMOR_FIRST 1u
#define RM_MODULE_ARMOR_LAST  10u
#define RM_MODULE_SPEEDMON_FIRST 11u
#define RM_MODULE_SPEEDMON_LAST  13u
#define RM_MODULE_RFID_IDX     14u
#define RM_MODULE_CAMERA_IDX   15u
#define RM_MODULE_LOCATOR_IDX  16u
#define RM_MODULE_POWERMGR_IDX 17u
#define RM_MODULE_CAPMGR_IDX   18u
#define RM_MODULE_EXT_A_FIRST  19u
#define RM_MODULE_EXT_A_LAST   25u
#define RM_MODULE_EXT_B_FIRST  26u
#define RM_MODULE_EXT_B_LAST   28u
#define RM_MODULE_EXT_C_FIRST  29u
#define RM_MODULE_EXT_C_LAST   31u
#define RM_MODULE_SERVER_IDX   32u

/* Individual module bits (golden indices, see table above). */
#define RM_MOD_BIT_LIGHT_IND RM_MOD_BIT(0)
#define RM_MOD_BIT_ARMOR(n)  RM_MOD_BIT(1u + (n))      /* n = 0..9  */
#define RM_MOD_BIT_SPEEDMON(n) RM_MOD_BIT(11u + (n))   /* n = 0..2  */
#define RM_MOD_BIT_RFID      RM_MOD_BIT(14)
#define RM_MOD_BIT_CAMERA    RM_MOD_BIT(15)
#define RM_MOD_BIT_LOCATOR   RM_MOD_BIT(16)
#define RM_MOD_BIT_POWERMGR  RM_MOD_BIT(17)
#define RM_MOD_BIT_CAPMGR    RM_MOD_BIT(18)
#define RM_MOD_BIT_EXT_A(n)  RM_MOD_BIT(19u + (n))     /* n = 0..6  */
#define RM_MOD_BIT_EXT_B(n)  RM_MOD_BIT(26u + (n))     /* n = 0..2  */
#define RM_MOD_BIT_EXT_C(n)  RM_MOD_BIT(29u + (n))     /* n = 0..2  */
#define RM_MOD_BIT_SERVER    RM_MOD_BIT(32)

/* Group masks over the 32-bit halves of the mask. */
#define RM_MOD_MASK_LIGHT_IND  0x00000001u /* bit 0: LightInd               */
#define RM_MOD_MASK_ARMORS     0x000007feu /* bits 1..10: Armor0-9          */
#define RM_MOD_MASK_SPEEDMON0  0x00000800u /* bit 11: SpeedMon0             */
#define RM_MOD_MASK_SPEEDMON0_2 0x00002800u /* bits 11+13: SpeedMon0/2      */
#define RM_MOD_MASK_SPEEDMON1  0x00001000u /* bit 12: SpeedMon1             */
#define RM_MOD_MASK_RFID       0x00004000u /* bit 14: RFID                  */
#define RM_MOD_MASK_CAMERA     0x00008000u /* bit 15: Camera                */
#define RM_MOD_MASK_LOCATOR    0x00010000u /* bit 16: Locator               */
#define RM_MOD_MASK_POWERMGR   0x00020000u /* bit 17: PowerMgr              */
#define RM_MOD_MASK_CAPMGR     0x00040000u /* bit 18: CapMgr                */
#define RM_MOD_MASK_EXT_A      0x03f80000u /* bits 19..25: ExtA0-6          */
#define RM_MOD_MASK_EXT_B      0x1c000000u /* bits 26..28: ExtB0-2          */
#define RM_MOD_MASK_EXT_C      0xe0000000u /* bits 29..31: ExtC0-2          */

/*
 * Modules whose offline state is scanned by the light manager's
 * offline-effect computation: bits 1..10 (Armor0-9).
 */
#define RM_MOD_MASK_LIGHT_SCAN RM_MOD_MASK_ARMORS

#ifdef __cplusplus
}
#endif

#endif /* RM_DOMAIN_MODULE_BITS_H */
