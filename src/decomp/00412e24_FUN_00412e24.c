/* 00412e24 game_control_robot_handle (was FUN_00412e24) */
/* file-local game-control constants */
#define k_ms_per_sec 1000 /* milliseconds per second for request timeouts */
#define k_timeout_infinite 0xffff /* request parameter meaning "no timeout" */
#define k_light_bit_find_robot 0x400000 /* find-robot light-effect bit */
#define k_light_bit_revive 0x1000000 /* revive-progress light-effect bit */
#define k_light_bit_kick_out 0x2000000 /* kick-out light-effect bit */

void game_control_robot_handle(undefined4 event_id,int payload) __asm__("FUN_00412e24");
void game_control_robot_handle(undefined4 event_id,int payload)

{
  undefined1 power_limit_byte0;
  undefined1 power_limit_byte1;
  ushort request_word;
  ushort param_word;
  int power_cfg;
  undefined4 channel;
  uint fun_mask;
  undefined4 power_state;
  uint param_value;
  
  request_word = *(ushort *)(payload + 0xf);
  *(char *)(payload + 0xf) = (char)request_word;
  param_word = *(ushort *)(payload + 0x11);
  param_value = (uint)(param_word >> 8) | (param_word & 0xff) << 8;
  *(char *)(payload + 0x10) = (char)(request_word >> 8);
  *(char *)(payload + 0x11) = (char)param_word;
  *(char *)(payload + 0x12) = (char)(param_word >> 8);
  switch(request_word >> 8 | request_word << 8) {
  case 1:
    if (param_value * k_ms_per_sec == 0) {
      GameState_ClearLightEffectBits();
      return;
    }
    GameState_SetLightEffectBits(k_light_bit_find_robot);
    stimer_set_period_ms(g_game_find_robot_timer,param_value * k_ms_per_sec);
    channel = g_game_find_robot_timer;
    goto LAB_00412f40;
  case 2:
    channel = 0;
    if (param_value != 0) {
      channel = 0;
      power_state = 1;
      if (param_value != k_timeout_infinite) {
        power_mgr_config(0,1);
        stimer_set_period_ms(g_game_chassis_power_off_timer,param_value);
        channel = g_game_chassis_power_off_timer;
        goto LAB_00412f40;
      }
      goto LAB_00412f64;
    }
    break;
  case 3:
    if (param_value != 0) {
      channel = 1;
      power_state = 1;
      if (param_value == k_timeout_infinite) goto LAB_00412f64;
      power_mgr_config(1,1);
      stimer_set_period_ms(g_game_gimbal_power_off_timer,param_value);
      channel = g_game_gimbal_power_off_timer;
      goto LAB_00412f40;
    }
    channel = 1;
    break;
  case 4:
    channel = 2;
    if (param_value != 0) {
      channel = 2;
      power_state = 1;
      if (param_value == k_timeout_infinite) goto LAB_00412f64;
      power_mgr_config(2,1);
      stimer_set_period_ms(g_game_shooter_power_off_timer,param_value);
      channel = g_game_shooter_power_off_timer;
      goto LAB_00412f40;
    }
    break;
  case 5:
    GameState_SetLightEffectBits(k_light_bit_revive);
    light_manager_set_revive_progress(*(undefined2 *)(payload + 0x11));
    return;
  case 6:
    enter_kick_out_mode();
    GameState_SetLightEffectBits(k_light_bit_kick_out);
    if (param_value == k_timeout_infinite) {
      return;
    }
    stimer_set_period_ms(g_game_kick_out_timer,param_value * k_ms_per_sec);
    channel = g_game_kick_out_timer;
LAB_00412f40:
    stimer_reset(channel);
    return;
  case 7:
    if (param_value == 0) {
      power_cfg = RobotCfgTab_GetPowerLimit();
      power_limit_byte0 = *(undefined1 *)(power_cfg + 2);
      power_limit_byte1 = *(undefined1 *)(power_cfg + 3);
    }
    else {
      power_cfg = RobotCfgTab_GetPowerLimit();
      power_limit_byte0 = *(undefined1 *)(power_cfg + 4);
      power_limit_byte1 = *(undefined1 *)(power_cfg + 5);
    }
    channel = __floatsisf((int)CONCAT11(power_limit_byte0,power_limit_byte1));
    PowerSetL2PowerBuffer(channel);
    return;
  case 8:
    fun_mask = sysparam_get_fun_mask();
    if (param_value == 0) {
      if ((fun_mask & 8) == 0) goto LAB_004130dc;
    }
    else if ((fun_mask & 8) != 0) goto LAB_004130dc;
    sysparam_set_fun_mask(fun_mask ^ 8);
    sysparam_save();
LAB_004130dc:
    RobotCfgTab_SetValid(0);
    return;
  default:
    return;
  }
  power_state = 2;
LAB_00412f64:
  power_mgr_config(channel,power_state);
  return;
}


