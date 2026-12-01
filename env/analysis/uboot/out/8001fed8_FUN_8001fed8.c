/* 8001fed8 FUN_8001fed8 */

undefined4 FUN_8001fed8(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  FUN_8001729c(DAT_8002abb4 + -0x6850);
  iVar1 = 0;
  iVar2 = DAT_8002abb4 + -0x6844;
  iVar3 = DAT_8002abb4 + -0x6838;
  for (; param_2 <= param_3; param_2 = param_2 + 1) {
    FUN_80020d78(*(undefined4 *)(param_1 + 0x14),param_2 * *(int *)(param_1 + 0x10),
                 *(int *)(param_1 + 0x10),*(undefined1 *)(param_1 + 0x1c));
    if (iVar1 == 0x27) {
      FUN_80017250(iVar2);
      iVar1 = 0;
    }
    FUN_80017250(iVar3);
    iVar1 = iVar1 + 1;
  }
  FUN_8001729c(DAT_8002abb4 + -0x72d0);
  return 0;
}


