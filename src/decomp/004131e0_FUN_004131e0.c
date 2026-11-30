/* 004131e0 login_status_update_handle (was FUN_004131e0) */
/* event_id: unused; payload: login status; status_raw/status: byte-swapped status */

void login_status_update_handle(undefined4 event_id,int payload) __asm__("FUN_004131e0");
void login_status_update_handle(undefined4 event_id,int payload)

{
  uint status_raw;
  uint status;
  
  status_raw = *(uint *)(payload + 0xf);
  status = status_raw << 0x18 | status_raw >> 0x18 | status_raw >> 8 & 0xff00 | (status_raw & 0xff00) << 8;
  if (status == 1) {
    g_game_last_login_status = 3;
  }
  else if (status == 0) {
    RobotCfgTab_SetValid(0);
    g_game_robot_cfg_query_time = 0;
    wifi_connect_test = 1;
    gettimeofday((timeval *)&g_wifi_login_end_sec,(__timezone_ptr_t)0x0);
    g_game_last_login_status = 1;
  }
  else if (status == 2) {
    g_game_last_login_status = (undefined1)(status_raw >> 0x18);
  }
  return;
}


