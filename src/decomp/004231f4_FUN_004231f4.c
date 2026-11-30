/* 004231f4 light_manager_decay_heat_glow_ch4 (was FUN_004231f4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* file-local robot type constant */
#define k_robot_type_speed_mon 5 /* robot type that gets the speed-monitor color variant */

void light_manager_decay_heat_glow_ch4(void) __asm__("FUN_004231f4");
void light_manager_decay_heat_glow_ch4(void)

{
  int color_variant;
  undefined4 color_word;
  undefined1 sendcfg_req_buf [28];
  
  color_variant = sysparam_get_robottype();
  color_variant = (uint)(color_variant == k_robot_type_speed_mon) << 1;
  if (g_light_fx_tick_d < 2) {
    if ((g_light_shooter_fx_mask & 2) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_team_color,1);
    }
    if ((g_light_shooter_fx_mask & 8) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
      color_word = g_light_team_color;
LAB_004232a0:
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    }
  }
  else {
    if (3 < g_light_fx_tick_d) {
      if (g_light_fx_tick_d < 6) {
        if ((g_light_shooter_fx_mask & 2) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffd;
          stimer_stop(g_light_shooter_timer_0);
        }
        if ((g_light_shooter_fx_mask & 8) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfff7;
          stimer_stop(g_light_shooter_timer_1);
        }
        if ((g_light_shooter_fx_mask & 0x20) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
          stimer_stop(g_light_shooter_timer_2);
        }
      }
      goto LAB_0042347c;
    }
    if ((g_light_shooter_fx_mask & 2) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,1);
    }
    if ((g_light_shooter_fx_mask & 8) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
      color_word = g_light_active_color;
      goto LAB_004232a0;
    }
  }
  if ((g_light_shooter_fx_mask & 0x20) != 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_team_color,1);
  }
LAB_0042347c:
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}


