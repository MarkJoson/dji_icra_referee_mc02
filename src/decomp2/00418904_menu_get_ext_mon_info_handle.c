/* 00418904 menu_get_ext_mon_info_handle */

void menu_get_ext_mon_info_handle(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char acStack_20 [20];
  
  strncpy(acStack_20,(char *)(param_2 + 0x13),0xe);
  pcVar4 = &DAT_0048b1c0;
  iVar2 = 0;
  do {
    iVar3 = iVar2 + 1;
    if (*pcVar4 == '\0') {
      iVar2 = iVar2 * 0x15;
      memcpy((void *)((int)&DAT_0048b1c1 + iVar2),(void *)(param_2 + 0xf),0x12);
      (&DAT_0048b1d3)[iVar2] = *(undefined1 *)(param_2 + 8);
      uVar1 = *(undefined1 *)(param_2 + 9);
      (&DAT_0048b1d2)[iVar2] = 0;
      (&DAT_0048b1d4)[iVar2] = uVar1;
      (&DAT_0048b1c0)[iVar2] = 1;
      DAT_0048b0fd = 1;
      return;
    }
    pcVar4 = pcVar4 + 0x15;
    iVar2 = iVar3;
  } while (iVar3 != 8);
  return;
}


