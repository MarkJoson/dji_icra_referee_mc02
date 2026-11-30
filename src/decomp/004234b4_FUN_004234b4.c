/* 004234b4 light_manager_show_steady_team_ch4 (was FUN_004234b4) */
/* WARNING: Removing unreachable block (ram,0x004234d4) */

/* file-local light constants */
#define k_light_blink_interval 10 /* effect ticks between steady color updates */
#define k_robot_type_speed_mon 5 /* robot type using the external speed monitor */

void light_manager_show_steady_team_ch4(void) __asm__("FUN_004234b4");
void light_manager_show_steady_team_ch4(void)

{
  int call_rv;
  undefined1 sendcfg_req_buf [24];
  
  if (g_light_fx_tick_d % k_light_blink_interval != 0) goto LAB_004235b8;
  call_rv = sysparam_get_robottype();
  if (call_rv == k_robot_type_speed_mon) {
    call_rv = RobotState_GetWorkMode();
    if ((call_rv == 2) || (g_light_module_color_variant != '\x02')) {
LAB_0042353c:
      g_light_module_color_variant = '\x02';
    }
    else {
      g_light_module_color_variant = '\0';
    }
  }
  else {
    call_rv = get_ext_speed_mon_en();
    if (call_rv != 0) goto LAB_0042353c;
    g_light_module_color_variant = '\0';
  }
  protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
  protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
  protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
LAB_004235b8:
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}


