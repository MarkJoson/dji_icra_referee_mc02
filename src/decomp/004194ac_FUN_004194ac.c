/* 004194ac FUN_004194ac */

void FUN_004194ac(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined4 *local_28 [6];
  unsigned char __pad16[16]; unsigned char __frame[5653];
#define local_10 (*( byte * )( __frame + 0 ))
#define local_f (*( byte * )( __frame + 1 ))
#define local_e (*( byte * )( __frame + 2 ))
#define local_d (*( byte * )( __frame + 3 ))

  iVar1 = UiPageGetEvent(param_1,0x10);
  if (iVar1 != 0) {
    snprintf(*(char **)(param_1 + 0x14),0x20,LINE_NAME_CARD_TYPE_SET,(uint)DAT_0048aed7);
    snprintf(*(char **)(param_1 + 0x18),0x20,LINE_NAME_CARD_AREA_SET,(uint)DAT_0048aed6);
    snprintf(*(char **)(param_1 + 0x1c),0x20,LINE_NAME_CARD_ID_SET,(uint)DAT_0048aed5);
    snprintf(*(char **)(param_1 + 0x20),0x20,LINE_NAME_CARD_SUBID_SET,(uint)DAT_0048aed4);
    UiPageCleanEvent(param_1,0x10);
    UiPageCleanEvent(param_1,4);
  }
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 != 0) {
    bVar2 = *(byte *)(param_1 + 4);
    if (bVar2 < 5) {
      if (bVar2 == 2) {
        DAT_0048aed0 = &DAT_0048aed6;
      }
      else if (bVar2 == 3) {
        DAT_0048aed0 = &DAT_0048aed5;
      }
      else if (bVar2 == 1) {
        DAT_0048aed0 = &DAT_0048aed7;
      }
      else {
        DAT_0048aed0 = &DAT_0048aed4;
      }
      UiPageDynamicInit(local_28,0x1e,DAT_0048aed0);
      if (local_28[0] == (undefined4 *)0x0) {
        return;
      }
      local_28[0][0x65] = FUN_00418468;
      *local_28[0] = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
      *(undefined1 *)(local_28[0] + 1) = 1;
      *(undefined1 *)((int)local_28[0] + 5) = 0x1e;
      bVar2 = *(byte *)(param_1 + 4);
    }
    if (bVar2 == 5) {
      local_f = DAT_0048aed6;
      local_10 = DAT_0048aed7;
      local_e = DAT_0048aed5;
      local_d = DAT_0048aed4;
      protocol_sendcfg_receiver(local_28,4,7,0x1f);
      protocol_sendcfg_attr(local_28,1,0,0,0);
      protocol_sendcfg_version(local_28,1);
      protocol_send(local_28,0x1605,&local_10,8);
      UiTips(param_1,TIPS_COMMAND_SENT,500,1);
      protocol_send(local_28,0x1606,0,0);
      UiPageCleanEvent(param_1,4);
    }
  }
  CommonUiRefresh(param_1);
  return;
}


