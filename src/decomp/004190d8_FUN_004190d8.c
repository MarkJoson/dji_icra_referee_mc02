/* 004190d8 FUN_004190d8 */

void FUN_004190d8(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined1 *puVar5;
  unsigned char __pad16[16]; unsigned char __frame[68];
#define local_10 (*( undefined4 * )( __frame + 0 ))
#define local_c (*( undefined4 * )( __frame + 4 ))

  iVar2 = UiPageGetEvent(param_1,0x10);
  if (iVar2 != 0) {
    UiPageCleanEvent(param_1,0x10);
  }
  iVar2 = UiPageGetEvent(param_1,4);
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_1 + 4);
    if (cVar1 == '\x02') {
      coredump_clear(param_1);
      UiTips(param_1,*(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4),1000,1);
    }
    else if (cVar1 == '\x03') {
      UiTips(param_1,*(undefined4 *)(param_1 + 0x1c),1000,1);
      coredump_test();
    }
    else if (cVar1 == '\x01') {
      iVar2 = get_coredump_enable();
      set_coredump_enable(iVar2 == 0,1);
      UiPageSetEvent(param_1,1);
    }
    UiPageCleanEvent(param_1,4);
  }
  iVar2 = UiPageGetEvent(param_1,1);
  if (iVar2 != 0) {
    get_coredump_info(&local_c,&local_10);
    iVar2 = get_coredump_enable();
    CommonUiRefreshCheckBoxEx(param_1,iVar2 != 0,1);
    CommonUiRefresh(param_1);
    puVar5 = COREDUMP_PAGE_USEAGE;
    uVar4 = __extendsfdf2(local_10);
    buffer_TextPrintf(0,0,0x24,0,puVar5,local_c,uVar4);
    uVar3 = get_coredump_free_space();
    puVar5 = COREDUMP_PAGE_USEAGE2;
    uVar3 = __floatunsisf(uVar3);
    uVar3 = __mulsf3(uVar3,DAT_004472cc);
    uVar3 = __mulsf3(uVar3,DAT_004472cc);
    uVar4 = __extendsfdf2(uVar3);
    buffer_TextPrintf(0,0,0x30,0,puVar5,local_c,uVar4);
    oled_refresh();
  }
  return;
}


