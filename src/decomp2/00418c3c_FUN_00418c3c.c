/* 00418c3c FUN_00418c3c */

void FUN_00418c3c(int param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined4 *local_28 [6];
  
  uVar2 = sysparam_get_fun_mask();
  CommonUiRefreshCheckBoxEx(param_1,(uint)((uVar2 & 8) != 0) << 1,2);
  iVar3 = UiPageGetEvent(param_1,4);
  if (iVar3 != 0) {
    cVar1 = *(char *)(param_1 + 4);
    if (cVar1 == '\x02') {
      sysparam_set_fun_mask(uVar2 ^ 8);
      RobotCfgTab_SetValid(0);
      sysparam_save();
    }
    else if (cVar1 == '\x04') {
      if (DAT_00485028 == '\x02') {
        DAT_00485028 = '\x01';
        protocol_sendcfg_receiver(local_28,0x93,0,0);
        protocol_send_v0(local_28,0x2003,&DAT_00485028,3);
        puVar4 = TIPS_BASE_SHIELD_TURN_ON;
      }
      else {
        DAT_00485028 = '\x02';
        protocol_sendcfg_receiver(local_28,0x93,0,0);
        protocol_send_v0(local_28,0x2003,&DAT_00485028,3);
        puVar4 = TIPS_BASE_SHIELD_TURN_OFF;
      }
      UiTips(param_1,puVar4,2000,1);
    }
    else if (cVar1 == '\x01') {
      UiPageDynamicInit(local_28,0x21,0);
      if (local_28[0] == (undefined4 *)0x0) {
        return;
      }
      local_28[0][0x65] = FUN_00418de4;
      *local_28[0] = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
      *(undefined1 *)(local_28[0] + 1) = 1;
      *(undefined1 *)((int)local_28[0] + 5) = 0;
    }
    UiPageSetEvent(param_1,1);
    UiPageCleanEvent(param_1,4);
  }
  return;
}


