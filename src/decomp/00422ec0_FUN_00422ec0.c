/* 00422ec0 FUN_00422ec0 */

void FUN_00422ec0(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar4 < 3) {
    uVar1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0x10));
    uVar2 = Shooter_GetSpeedThreshold(uVar4);
    iVar3 = __gtsf2(uVar1,uVar2);
    if (0 < iVar3) {
      uVar1 = Shooter_GetSpeedThreshold(uVar4);
      iVar3 = __gtsf2(uVar1,0);
      if (0 < iVar3) {
        stimer_set_period_ms((&DAT_004913c8)[uVar4],600);
        stimer_reset((&DAT_004913c8)[uVar4]);
        if (uVar4 == 1) {
          DAT_00491674 = DAT_00491674 | 8;
        }
        else if (uVar4 == 2) {
          DAT_00491674 = DAT_00491674 | 0x20;
        }
        else {
          DAT_00491674 = DAT_00491674 | 2;
        }
      }
    }
  }
  return;
}


