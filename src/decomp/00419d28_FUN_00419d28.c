/* 00419d28 FUN_00419d28 */

void FUN_00419d28(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined4 *local_28 [6];
  
  uVar1 = sysparam_get_fun_mask();
  uVar4 = (uVar1 & 1) << 4;
  if ((uVar1 & 8) != 0) {
    uVar4 = uVar4 | 4;
  }
  CommonUiRefreshCheckBoxEx(param_1,uVar4 | DAT_00485024,0x7c);
  iVar2 = UiPageGetEvent(param_1,4);
  if ((iVar2 != 0) && (*(char *)(param_1 + 4) != '\0')) {
    switch(*(char *)(param_1 + 4)) {
    case '\x01':
      UiPageDynamicInit(local_28,0x21,0);
      if (local_28[0] == (undefined4 *)0x0) {
        return;
      }
      local_28[0][0x65] = FUN_00418de4;
      *local_28[0] = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
      *(undefined1 *)(local_28[0] + 1) = 1;
      *(undefined1 *)((int)local_28[0] + 5) = 0;
      break;
    case '\x03':
      sysparam_set_fun_mask(uVar1 ^ 8);
      RobotCfgTab_SetValid(0);
      break;
    case '\x04':
      DAT_00485024 = DAT_00485024 ^ 8;
      break;
    case '\x05':
      sysparam_set_fun_mask(uVar1 ^ 1);
      break;
    case '\x06':
      DAT_00485024 = DAT_00485024 ^ 0x20;
      break;
    case '\a':
      DAT_00485024 = DAT_00485024 ^ 0x40;
      break;
    case '\t':
      if (DAT_00485020 == '\x02') {
        DAT_00485020 = '\x01';
        protocol_sendcfg_receiver(local_28,0x93,0,0);
        protocol_send_v0(local_28,0x2003,&DAT_00485020,3);
        puVar5 = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        DAT_00485020 = '\x02';
        protocol_sendcfg_receiver(local_28,0x93,0,0);
        protocol_send_v0(local_28,0x2003,&DAT_00485020,3);
        puVar5 = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(param_1,puVar5,2000,1);
    }
    sysparam_save();
    iVar2 = sysparam_get_fun_en(0);
    if (iVar2 != 0) {
      enter_offline_mode();
    }
    if ((DAT_00485024 & 8) == 0) {
      RobotState_SetModuleInUse(0);
    }
    else {
      uVar3 = RobotCfgTab_GetModuleNum();
      RobotState_ModuleInUseUpdate(uVar3);
    }
    if ((DAT_00485024 & 0x20) == 0) {
      light_manager_off();
    }
    else {
      light_manager_on();
    }
    if ((DAT_00485024 & 0x40) == 0) {
      light_manager_bullet_test_off();
    }
    else {
      light_manager_bullet_test_on();
    }
    UiPageSetEvent(param_1,1);
  }
  UiPageCleanEvent(param_1,0xc);
  return;
}


