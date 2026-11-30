/* 0043033c mon_power_mgr_switch_current_handler */

void mon_power_mgr_switch_current_handler(undefined4 cmd_ctx,int req_payload)

{
  g_power_mgr_switch_current_ch0 = *(undefined1 *)(req_payload + 0xf);
  g_power_mgr_switch_current_ch1 = *(undefined1 *)(req_payload + 0x10);
  g_power_mgr_switch_current_ch2 = *(undefined1 *)(req_payload + 0x11);
  return;
}


