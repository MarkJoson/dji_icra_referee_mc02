/* 004399f0 wifi_set_mac */

int wifi_set_mac(char *param_1,char param_2)

{
  int iVar1;
  undefined1 auStack_110 [128];
  char acStack_90 [132];
  
  if (param_1 != (char *)0x0) {
    memset(acStack_90,0,0x80);
    memset(auStack_110,0,0x80);
    if (param_2 == '\0') {
      fix_system("ifconfig wlan0 down");
      sprintf(acStack_90,"ifconfig wlan0 hw ether %s",param_1);
      fix_system(acStack_90);
      fix_system("ifconfig wlan0 up");
      return 0;
    }
    memset(acStack_90,0,0x80);
    sprintf(acStack_90,"fw_setenv macaddr %s",param_1);
    fix_system(acStack_90);
    strcpy(acStack_90,"fw_printenv|grep \'macaddr\'|awk -F \'=\' \'{print $2}\'");
    iVar1 = get_popen_result(acStack_90,auStack_110,0x80,1);
    if (-1 < iVar1) {
      iVar1 = memcmp(auStack_110,param_1,0x11);
      return -(uint)(iVar1 != 0);
    }
  }
  return -1;
}


