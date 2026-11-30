/* 00431978 WIFI_ConnToSsidType */

void WIFI_ConnToSsidType(uint param_1)

{
  int param3;
  undefined1 *puVar1;
  int iVar2;
  char acStack_38 [36];
  
  if (param_1 - 1 < 4) {
    enter_game_area();
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a2a4);
  DAT_0048a05c = 0;
  DAT_0048a050 = param_1;
  switch(param_1 & 0xff) {
  case 0:
    strcpy(s_uNkNoWn1297nxiFwp2Lk_0048a260,"uNkNoWn1297nxiFwp2Lk");
    puVar1 = "whatever";
    goto LAB_00431a58;
  case 1:
    puVar1 = rm_game_ssid_ext;
    break;
  case 2:
    puVar1 = rm_ready_ssid_ext;
    break;
  case 3:
    puVar1 = rm_game_unofficial_ssid_ext;
    goto LAB_00431a48;
  case 4:
    puVar1 = rm_ready_unofficial_ssid_ext;
LAB_00431a48:
    strcpy(s_uNkNoWn1297nxiFwp2Lk_0048a260,puVar1);
    puVar1 = "rmRM12345678";
    goto LAB_00431a58;
  default:
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a2a4);
    return;
  }
  strcpy(s_uNkNoWn1297nxiFwp2Lk_0048a260,puVar1);
  puVar1 = rm_game_ssid_passwd_ext;
LAB_00431a58:
  wifi_connect_ssid(s_uNkNoWn1297nxiFwp2Lk_0048a260,puVar1,1);
  iVar2 = 0x14;
  param3 = sysparam_get_robotid();
  snprintf(acStack_38,0x20,"Robot_%d",param3);
  wifi_set_ip_dhcp(acStack_38);
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a2a4);
  while ((param_1 != DAT_0048a054 && (param_1 != 0))) {
    iVar2 = iVar2 + -1;
    WIFI_UpdateConnStat();
    DAT_0048a05c = 0;
    sleepms(0x32);
    if (iVar2 == 0) {
      return;
    }
  }
  gettimeofday((timeval *)&DAT_01897cf8,(__timezone_ptr_t)0x0);
  return;
}


