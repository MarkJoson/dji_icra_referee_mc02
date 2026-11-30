/* 0042a8c0 FUN_0042a8c0 */

void FUN_0042a8c0(undefined4 param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  char *__src;
  undefined4 uVar3;
  unsigned char __pad16[16]; unsigned char __frame[5156];
#define local_50 (*( undefined4 * )( __frame + 0 ))
#define local_4c (*( undefined1 * )( __frame + 4 ))
#define local_4b (*( undefined1 * )( __frame + 5 ))
#define local_4a (*( undefined1 * )( __frame + 6 ))
#define local_49 (*( undefined1 * )( __frame + 7 ))

  char acStack_48 [36];
  undefined1 auStack_24 [28];
  
  uVar1 = *(uint *)(param_2 + 0xf);
  switch(uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8) {
  case 0:
    system("reboot");
    break;
  case 1:
                    /* WARNING: Subroutine does not return */
    exit(0);
  case 2:
    if (*(char *)(param_2 + 0x13) != '\0') {
      sysparam_set_robotid();
    }
    if (*(char *)(param_2 + 0x14) != '\0') {
      sysparam_set_robottype();
    }
    camera_update_channel();
    sysparam_save();
    break;
  case 3:
    memset(&local_50,0,0x2c);
    local_50 = 0x3000000;
    local_4c = sysparam_get_robotid();
    local_4b = sysparam_get_robottype();
    goto LAB_0042ab28;
  case 4:
    iVar2 = sysparam_get_fun_en(0);
    if ((iVar2 == 0) && (*(char *)(param_2 + 0x13) != '\0')) {
      sysparam_set_fun_en();
      enter_offline_mode();
    }
    else {
      iVar2 = sysparam_get_fun_en(0);
      if ((iVar2 != 0) && (*(char *)(param_2 + 0x13) == '\0')) {
        sysparam_set_fun_en(0,0);
      }
    }
    break;
  case 5:
    memset(&local_50,0,0x2c);
    local_50 = 0x5000000;
    local_4c = sysparam_get_fun_en(0);
    goto LAB_0042ab28;
  case 6:
    sysparam_set_remember_ssid("kamin_test_ap");
    prepare_work_mode(7);
    break;
  case 7:
    wifi_scan_ssid_test_set(*(undefined1 *)(param_2 + 0x13));
    break;
  case 8:
    memset(&local_50,0,0x2c);
    local_50 = 0x8000000;
    local_4c = WIFI_GetScanStatus();
    local_4b = WIFI_GetCurSignal();
    local_4a = WIFI_GetCurRssi();
    local_49 = WIFI_GetCurConnSsidType();
    __src = (char *)WIFI_GetCurSsid();
    strncpy(acStack_48,__src,0x20);
    goto LAB_0042ab28;
  case 9:
    memset(&local_50,0,0x2c);
    local_50 = 0x9000000;
    get_key_raw_value(&local_4c,&local_4b,&local_4a,&local_49);
    goto LAB_0042ab28;
  case 10:
    memset(&local_50,0,0x2c);
    local_50 = 0xa000000;
    local_4c = get_ir_code_verify();
LAB_0042ab28:
    protocol_sendcfg_receiver
              (auStack_24,*(undefined1 *)(param_2 + 8),*(byte *)(param_2 + 9) >> 5,
               *(byte *)(param_2 + 9) & 0x1f);
    protocol_sendcfg_version(auStack_24,1);
    protocol_sendcfg_attr(auStack_24,2,500,1,0);
    protocol_send(auStack_24,0x1414,&local_50,0x2c);
    break;
  case 0xb:
    oled_clear(*(undefined1 *)(param_2 + 0x13));
    oled_refresh();
    break;
  case 0xc:
    set_serverport(*(undefined1 *)(param_2 + 0x13));
    break;
  case 0xd:
    if ((*(byte *)(param_2 + 0x13) < 2) &&
       (uVar1 = sysparam_get_fun_en(2), *(byte *)(param_2 + 0x13) != uVar1)) {
      sysparam_set_fun_en(2,0);
      sysparam_save();
      uVar3 = sysparam_get_fun_en(2);
      language_update(uVar3);
    }
  }
  return;
}


