/* 004313b0 WIFI_UpdateConnStat */

undefined4 WIFI_UpdateConnStat(void)

{
  int status;
  uint lock_status;
  size_t ssid_len;
  uint ssid_idx;
  undefined1 *p_scan_byte;
  undefined4 ssid_type;
  unsigned char __pad16[16]; unsigned char __frame[52];
#define link_info (*( undefined1 (*)[2] )( __frame + 0 ))
#define link_rate (*( undefined2 * )( __frame + 2 ))
#define ssid_buf (*( char (*)[40] )( __frame + 4 ))

  /* Link info byte 0 = RSSI, byte 1 = signal; the SSID string follows at +4. */
  status = wifi_get_link_info(link_info,0);
  if (status != 0) {
    return 0xfffffffe;
  }
  lock_status = pthread_mutex_trylock((pthread_mutex_t *)&g_wifi_mutex);
  if ((lock_status & 0xff) != 0) {
    return 0xffffffff;
  }
  g_wifi_cur_rssi = link_info[0];
  g_wifi_cur_signal = link_info[1];
  g_wifi_cur_rate = link_rate;
  ssid_len = strlen(&g_wifi_cur_ssid_buf);
  if ((ssid_len & 0xff) != 0) {
    status = strncmp(&g_wifi_cur_ssid_buf,ssid_buf,0x20);
    ssid_type = 0;
    if (status == 0) goto LAB_004315d0;
  }
  lock_status = 0;
  p_scan_byte = link_info;
  do {
    ssid_idx = lock_status & 0xff;
    if (p_scan_byte[4] == '\n') goto LAB_00431474;
    lock_status = lock_status + 1;
    p_scan_byte = link_info + lock_status;
  } while (lock_status != 0x20);
  ssid_idx = 0x1f;
LAB_00431474:
  ssid_buf[ssid_idx] = '\0';
  strncpy(&g_wifi_cur_ssid_buf,ssid_buf,0x20);
  g_wifi_cur_ssid_last = 0;
  status = strcmp(ssid_buf,"uNkNoWn1297nxiFwp2Lk");
  if (((status == 0) || (status = strcmp(ssid_buf,"unknown"), status == 0)) || (ssid_buf[0] == '\0')) {
    g_wifi_cur_ssid_type = 0;
    g_wifi_cur_rssi = 0;
    g_wifi_cur_signal = 0;
    g_wifi_cur_rate = 0;
  }
  else {
    status = strcmp(ssid_buf,rm_game_ssid_ext);
    if (status == 0) {
      status = RobotState_GetArea();
      ssid_type = 1;
      if (status != 1) goto LAB_0043150c;
    }
    else {
LAB_0043150c:
      status = strcmp(ssid_buf,rm_ready_ssid_ext);
      if ((status == 0) &&
         ((status = RobotState_GetArea(), status == 2 || (status = RobotState_GetArea(), status == 3))))
      {
        ssid_type = 2;
      }
      else {
        status = strcmp(ssid_buf,rm_game_unofficial_ssid_ext);
        if ((status == 0) && (status = RobotState_GetArea(), status == 4)) {
          ssid_type = 3;
        }
        else {
          status = strcmp(ssid_buf,rm_ready_unofficial_ssid_ext);
          ssid_type = 5;
          if (status == 0) {
            status = RobotState_GetArea();
            if ((status == 5) || (status = RobotState_GetArea(), status == 6)) {
              ssid_type = 4;
            }
            else {
              ssid_type = 5;
            }
          }
        }
      }
    }
    g_wifi_cur_ssid_type = ssid_type;
  }
  ssid_type = 1;
LAB_004315d0:
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return ssid_type;
}


