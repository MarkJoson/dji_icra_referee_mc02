/* 0042b8b0 FUN_0042b8b0 */

void FUN_0042b8b0(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&DAT_00491ce0)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  *(undefined4 *)(&DAT_00491ce4 + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0x13);
  *(undefined4 *)(&DAT_00491ce8 + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0xf);
  return;
}


