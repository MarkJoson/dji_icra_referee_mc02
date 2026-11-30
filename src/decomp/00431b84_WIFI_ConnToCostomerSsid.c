/* 00431b84 WIFI_ConnToCostomerSsid */

void WIFI_ConnToCostomerSsid(char *ssid)

{
  int robot_id;
  char dhcp_name_buf [36];
  
  enter_custom_area();
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_setup_ssid_type = 5;
  strncpy(g_wifi_setup_ssid_buf,ssid,0x1f);
  g_wifi_setup_ssid_last = 0;
  wifi_connect_ssid(g_wifi_setup_ssid_buf,"12345678",0);
  robot_id = sysparam_get_robotid();
  snprintf(dhcp_name_buf,0x20,"Robot_%d",robot_id);
  wifi_set_ip_dhcp(dhcp_name_buf);
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return;
}


