/* 00422ec0 light_manager_shooter_speed_heat_cb (was FUN_00422ec0) */
/* file-local light constant */
#define k_shooter_heat_hold_ms 600 /* hit-light hold time after an over-speed shot */

void light_manager_shooter_speed_heat_cb(undefined4 event_id,int payload) __asm__("FUN_00422ec0");
void light_manager_shooter_speed_heat_cb(undefined4 event_id,int payload)

{
  undefined4 speed_f;
  undefined4 threshold_f;
  int cmp_result;
  uint heat_index;
  
  heat_index = *(byte *)(payload + 9) & 0x1f;
  if (heat_index < 3) {
    speed_f = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x10));
    threshold_f = Shooter_GetSpeedThreshold(heat_index);
    cmp_result = __gtsf2(speed_f,threshold_f);
    if (0 < cmp_result) {
      speed_f = Shooter_GetSpeedThreshold(heat_index);
      cmp_result = __gtsf2(speed_f,0);
      if (0 < cmp_result) {
        stimer_set_period_ms((&g_light_shooter_timer_0)[heat_index],k_shooter_heat_hold_ms);
        stimer_reset((&g_light_shooter_timer_0)[heat_index]);
        if (heat_index == 1) {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 8;
        }
        else if (heat_index == 2) {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 0x20;
        }
        else {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 2;
        }
      }
    }
  }
  return;
}


