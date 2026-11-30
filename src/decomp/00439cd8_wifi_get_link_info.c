/* 00439cd8 wifi_get_link_info */

undefined4 wifi_get_link_info(undefined1 *param_1,char param_2)

{
  undefined4 uVar1;
  int iVar2;
  char acStack_110 [31];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_f1 (*( undefined1 * )( __frame + 0 ))
  char acStack_90 [132];
  
  memset(acStack_90,0,0x80);
  memset(acStack_110,0,0x80);
  uVar1 = 0xffffffff;
  if (param_1 != (undefined1 *)0x0) {
    if (param_2 != '\0') {
      memset(acStack_90,0,0x80);
      strcpy(acStack_90,"iwinfo > /tmp/wifi.info");
      fix_system(acStack_90);
    }
    memset(acStack_90,0,0x80);
    strcpy(acStack_90,
           "grep -i link /tmp/wifi.info| awk \'{print $6}\' | awk -F \"\\/\" \'{print $1}\' ");
    iVar2 = get_popen_result(acStack_90,acStack_110,0x80,0);
    uVar1 = 0xfffffffe;
    if (0 < iVar2) {
      iVar2 = atoi(acStack_110);
      *param_1 = (char)iVar2;
      memset(acStack_90,0,0x80);
      strcpy(acStack_90,"grep -i Signal /tmp/wifi.info| awk \'{print $2}\'");
      iVar2 = get_popen_result(acStack_90,acStack_110,0x80,0);
      uVar1 = 0xfffffffd;
      if (0 < iVar2) {
        iVar2 = atoi(acStack_110);
        param_1[1] = (char)iVar2;
        memset(acStack_90,0,0x80);
        strcpy(acStack_90,
               "grep -i ssid /tmp/wifi.info| sed -e \"s/\\\"//g\" -e \"s/wlan.*SSID: //\" ");
        iVar2 = get_popen_result(acStack_90,acStack_110,0x80,0);
        if (0 < iVar2) {
          local_f1 = 0;
          memset(param_1 + 4,0,0x20);
          strcpy(param_1 + 4,acStack_110);
        }
        memset(acStack_90,0,0x80);
        strcpy(acStack_90,"grep -i \"Bit Rate\" /tmp/wifi.info| awk \'{print $3}\' ");
        iVar2 = get_popen_result(acStack_90,acStack_110,0x80,0);
        if (iVar2 < 1) {
          uVar1 = 0xfffffffc;
        }
        else {
          iVar2 = atoi(acStack_110);
          *(short_u *)(param_1 + 2) = (short)iVar2;
          uVar1 = 0;
        }
      }
    }
  }
  return uVar1;
}


