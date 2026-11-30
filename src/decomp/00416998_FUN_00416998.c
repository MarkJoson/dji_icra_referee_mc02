/* 00416998 FUN_00416998 */

void FUN_00416998(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined1 auStack_28 [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( undefined4 * )( __frame + 0 ))
#define local_c (*( undefined4 * )( __frame + 4 ))

  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 == 0) goto LAB_00416a48;
  if (*(char *)(param_1 + 4) == '\x01') {
    local_10 = 0x78000000;
    local_c = 0xc8000000;
    protocol_sendcfg_receiver(auStack_28,0x10,0,0);
    uVar2 = 0x1a03;
    puVar3 = &local_10;
    uVar4 = 8;
LAB_00416a28:
    protocol_send_v0(auStack_28,uVar2,puVar3,uVar4);
    UiPageSetCurrent(&PTR_s_CapMeasureInfoPage_00486f1c);
  }
  else if (*(char *)(param_1 + 4) == '\x02') {
    protocol_sendcfg_receiver(auStack_28,0x10,0,0);
    uVar2 = 0x1a05;
    puVar3 = (undefined4 *)0x0;
    uVar4 = 0;
    goto LAB_00416a28;
  }
  UiPageCleanEvent(param_1,4);
LAB_00416a48:
  CommonUiRefresh(param_1);
  return;
}


