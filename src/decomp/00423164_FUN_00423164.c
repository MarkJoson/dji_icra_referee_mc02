/* 00423164 light_manager_blink_purple_robot_ch3 (was FUN_00423164) */
/* file-local robot type constant */
#define k_robot_type_purple 0x80 /* robot type rendered with the purple blink effect */

void light_manager_blink_purple_robot_ch3(void) __asm__("FUN_00423164");
void light_manager_blink_purple_robot_ch3(void)

{
  int robot_type;
  undefined1 sendcfg_req_buf [24];
  
  robot_type = sysparam_get_robottype();
  if (robot_type == k_robot_type_purple) {
    protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
    if (g_light_fx_tick_c < 3) {
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,LIGHT_PURPLE,1);
    }
    g_light_fx_tick_c = g_light_fx_tick_c + 1;
    if (g_light_fx_tick_c == 0xffffffff) {
      g_light_fx_tick_c = 1;
    }
  }
  else {
    light_manager_show_lurk_team_ch3();
  }
  return;
}


