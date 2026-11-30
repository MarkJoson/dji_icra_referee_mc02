/* 00431978 WIFI_ConnToSsidType */

void WIFI_ConnToSsidType(uint ssid_type)

{
  int robot_id;
  undefined1 *p_ssid_or_passwd;
  int retry_count;
  char dhcp_name_buf [36];
  
  if (ssid_type - 1 < 4) {
    enter_game_area();
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_cur_rssi = 0;
  g_wifi_setup_ssid_type = ssid_type;
  switch(ssid_type & 0xff) {
  case 0:
    strcpy(g_wifi_setup_ssid_buf,"uNkNoWn1297nxiFwp2Lk");
    p_ssid_or_passwd = "whatever";
    goto LAB_00431a58;
  case 1:
    p_ssid_or_passwd = rm_game_ssid_ext;
    break;
  case 2:
    p_ssid_or_passwd = rm_ready_ssid_ext;
    break;
  case 3:
    p_ssid_or_passwd = rm_game_unofficial_ssid_ext;
    goto LAB_00431a48;
  case 4:
    p_ssid_or_passwd = rm_ready_unofficial_ssid_ext;
LAB_00431a48:
    strcpy(g_wifi_setup_ssid_buf,p_ssid_or_passwd);
    p_ssid_or_passwd = "rmRM12345678";
    goto LAB_00431a58;
  default:
    pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
    return;
  }
  strcpy(g_wifi_setup_ssid_buf,p_ssid_or_passwd);
  p_ssid_or_passwd = rm_game_ssid_passwd_ext;
LAB_00431a58:
  wifi_connect_ssid(g_wifi_setup_ssid_buf,p_ssid_or_passwd,1);
  retry_count = 0x14;
  robot_id = sysparam_get_robotid();
  snprintf(dhcp_name_buf,0x20,"Robot_%d",robot_id);
  wifi_set_ip_dhcp(dhcp_name_buf);
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  while ((ssid_type != g_wifi_cur_ssid_type && (ssid_type != 0))) {
    retry_count = retry_count + -1;
    WIFI_UpdateConnStat();
    g_wifi_cur_rssi = 0;
    sleepms(0x32);
    if (retry_count == 0) {
      return;
    }
  }
  gettimeofday((timeval *)&g_wifi_ssid_check_sec,(__timezone_ptr_t)0x0);
  return;
}


