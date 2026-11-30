/* 00412d00 FUN_00412d00 */

void FUN_00412d00(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&DAT_0048ae50)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  (&DAT_0048ae54)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x13);
  (&DAT_0048ae58)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x17);
  return;
}


