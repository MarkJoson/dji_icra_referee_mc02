/* 00417828 FUN_00417828 (added from Ghidra) */

/* WARNING: Removing unreachable block (ram,0x00417ebc) */

void FUN_00417828(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  uint extraout_v1;
  uint uVar10;
  char cVar11;
  byte bVar12;
  byte bVar13;
  char acStack_60 [8];
  uint uStack_58;
  uint uStack_54;
  char acStack_50 [8];
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  uint uStack_38;
  int iStack_34;
  uint uStack_30;
  
  if ((DAT_0048a7c6 == '\x01') && (beginning_flag != '\0')) {
    oled_clear(0);
    oled_show_text(0,0,0x80,0x40,2,MAIN_FACTORY_TIP);
    goto LAB_00417e6c;
  }
  RobotState_ModuleGetRealOffline(acStack_50);
  module_state_errno_fault_inuse_get(acStack_60);
  cVar11 = acStack_50[0];
  uStack_40 = uStack_48;
  uStack_3c = uStack_44;
  uStack_38 = uStack_58;
  if (((cRam00488730 != acStack_60[0]) || (cRam00488731 != acStack_50[0])) ||
     (uVar10 = (uint)bRam0048872f, uVar1 = module_state_errno_get(DAT_0048afa9), uVar10 != uVar1)) {
    cRam00488730 = acStack_60[0];
    cRam00488731 = acStack_50[0];
    bRam0048872f = module_state_errno_get(DAT_0048afa9);
    UiPageSetEvent(param_1,1);
  }
  uVar1 = RobotState_GetWorkMode();
  if (bRam0048872e != uVar1) {
    bRam0048872e = (byte)uVar1;
    UiPageSetEvent(param_1,1);
  }
  iVar2 = WIFI_GetCurRssi();
  if (iVar2 == 0) {
    iVar2 = WIFI_GetSetupSsidType();
    iVar3 = WIFI_GetCurConnSsidType();
    uVar10 = 0;
    if ((iVar2 == iVar3) && (iVar2 = WIFI_GetCurConnSsidType(), iVar2 != 0)) {
      iVar2 = 1;
      goto LAB_00417ea8;
    }
  }
  else {
LAB_00417ea8:
    uVar10 = (uint)(iVar2 * 5) / 0x46 + 1;
  }
  if (5 < uVar10) {
    uVar10 = 5;
  }
  if (bRam0048872d != uVar10) {
    bRam0048872d = (byte)uVar10;
    UiPageSetEvent(param_1,1);
  }
  iVar2 = WIFI_GetSetupSsidType();
  iVar3 = WIFI_GetCurConnSsidType();
  if ((iRam0048afa4 != iVar2) || (iRam0048afa0 != iVar3)) {
    iRam0048afa0 = iVar3;
    iRam0048afa4 = iVar2;
    UiPageSetEvent(param_1,1);
  }
  iVar4 = UiPageGetEvent(param_1,3);
  if (iVar4 != 0) {
    cVar11 = acStack_60[0] + cVar11;
    if (cVar11 == '\0') {
      scroll_text_clear(0x48afac);
      oled_show_picture(0,0,&UNK_00446c78,0);
      iVar4 = WIFI_GetSetupSsidType();
      if (iVar4 != 0) {
        iVar4 = WIFI_GetSetupSsidType();
        iVar5 = WIFI_GetCurConnSsidType();
        if (iVar4 == iVar5) {
          iVar4 = RobotState_ModuleIsOnLine(0x20);
          if (iVar4 != 0) goto LAB_00417d94;
          puVar6 = MAIN_PAGE_LOGGING_IN;
        }
        else {
          puVar6 = MAIN_PAGE_WIFI_CONNECTING;
        }
        buffer_TextPrintf(0,0,0x34,0,puVar6);
      }
    }
    else {
      oled_clear(0);
      oled_show_picture(0x10,10,&UNK_00446bb0,0);
      if (cVar11 == '\x01') {
        puVar6 = MAIN_PAGE_SINGLE_MODULE_STRFMT;
      }
      else {
        puVar6 = MAIN_PAGE_MUTI_MODULE_STRFMT;
      }
      buffer_TextPrintf(0,0x3c,0x12,0,puVar6,cVar11);
      buffer_TextPrintf(0,0x40,0x22,0,MAIN_PAGE_MODULE_FAULT);
      iStack_34 = (int)DAT_0048afa8;
      uStack_30 = uStack_38 | uStack_40;
      uStack_54 = uStack_54 | uStack_3c;
      bVar12 = DAT_0048afa9;
      while (__lshrdi3(uStack_30,uStack_54,bVar12), (extraout_v1 & 1) == 0) {
        if (iStack_34 == 0) {
          bVar13 = bVar12 + 1;
          bVar12 = 0;
        }
        else {
          bVar13 = bVar12 - 1;
          bVar12 = 0x20;
        }
        if (bVar13 < 0x21) {
          bVar12 = bVar13;
        }
      }
      DAT_0048afa9 = bVar12;
      if (cVar11 == '\x01') {
        iVar4 = module_state_errno_get(bVar12);
        if (iVar4 == 0xff) {
          uVar7 = GetModuleNameStr(DAT_0048afa9);
          scroll_text(0x48afac,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,uVar7);
        }
        else {
          uVar7 = GetModuleNameStr(DAT_0048afa9);
          uVar8 = module_state_errno_get(DAT_0048afa9);
          uVar9 = module_state_errno_get(DAT_0048afa9);
          uVar9 = module_status_code_str_get(uVar9);
          scroll_text(0x48afac,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,uVar7,uVar8,uVar9);
        }
      }
      else {
        iVar4 = module_state_errno_get(bVar12);
        if (iVar4 == 0xff) {
          uVar7 = GetModuleNameStr(DAT_0048afa9);
          scroll_text(0x48afac,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,uVar7);
        }
        else {
          uVar7 = GetModuleNameStr(DAT_0048afa9);
          uVar8 = module_state_errno_get(DAT_0048afa9);
          uVar9 = module_state_errno_get(DAT_0048afa9);
          uVar9 = module_status_code_str_get(uVar9);
          scroll_text(0x48afac,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,uVar7,uVar8,uVar9);
        }
        oled_show_picture(0,0x34,&UNK_00447080,0);
      }
    }
LAB_00417d94:
    if (iVar2 != 0) {
      if ((iVar2 == 4) || ((iVar4 = 4, iVar2 != 5 && (iVar4 = 0, iVar2 == 2)))) {
        iVar4 = 2;
      }
      if (iVar2 == iVar3) {
        iVar4 = iVar4 + 1;
      }
      oled_show_picture(0x5c,0,&UNK_004470a0 + iVar4 * 8,0);
    }
    oled_show_picture(0x68,0,&UNK_00447160 + uVar10 * 8,0);
    if (uVar1 != 2) {
      oled_show_picture(2,0,&UNK_004472b0,0);
    }
    uVar1 = sysparam_get_fun_mask();
    if ((uVar1 & 8) != 0) {
      oled_show_picture(0x74,0xc,&UNK_00446a6c,0);
    }
    UiPageCleanEvent(param_1,1);
  }
  scroll_text_refresh(0x48afac);
LAB_00417e6c:
  oled_refresh();
  return;
}


