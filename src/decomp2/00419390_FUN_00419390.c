/* 00419390 FUN_00419390 */

void FUN_00419390(int param_1)

{
  char cVar1;
  int iVar2;
  undefined1 auStack_28 [28];
  
  iVar2 = UiPageGetEvent(param_1,0x10);
  if (iVar2 != 0) {
    UiPageCleanEvent(param_1,0x10);
    UiPageCleanEvent(param_1,4);
  }
  iVar2 = UiPageGetEvent(param_1,4);
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_1 + 4);
    if (cVar1 == '\x02') {
      DAT_0048aed8 = 1;
    }
    else if (cVar1 == '\x03') {
      DAT_0048aed8 = 2;
    }
    else {
      DAT_0048aed8 = 0xff;
      if (cVar1 == '\x01') {
        DAT_0048aed8 = 0;
      }
    }
    protocol_sendcfg_receiver(auStack_28,4,7,0x1f);
    protocol_sendcfg_attr(auStack_28,1,0,0,0);
    protocol_sendcfg_version(auStack_28,1);
    protocol_send(auStack_28,0x1406,&DAT_0048aed8,1);
    UiTips(param_1,TIPS_COMMAND_SENT,2000,1);
    UiPageCleanEvent(param_1,4);
  }
  CommonUiRefresh(param_1);
  return;
}


