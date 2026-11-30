/* 00431b84 WIFI_ConnToCostomerSsid */

void WIFI_ConnToCostomerSsid(char *param_1)

{
  int param3;
  char acStack_38 [36];
  
  enter_custom_area();
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a2a4);
  DAT_0048a050 = 5;
  strncpy(s_uNkNoWn1297nxiFwp2Lk_0048a260,param_1,0x1f);
  DAT_0048a27f = 0;
  wifi_connect_ssid(s_uNkNoWn1297nxiFwp2Lk_0048a260,"12345678",0);
  param3 = sysparam_get_robotid();
  snprintf(acStack_38,0x20,"Robot_%d",param3);
  wifi_set_ip_dhcp(acStack_38);
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a2a4);
  return;
}


