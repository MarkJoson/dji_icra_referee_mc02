/* 0042e1a8 armor_get_cpuid_handler */

void armor_get_cpuid_handler(undefined4 param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  short_u *psVar4;
  short sVar5;
  
  uVar2 = (uint)DAT_00491f50;
  if (uVar2 < 0xb) {
    sVar5 = (*(byte *)(param_2 + 9) & 0x1f) + 0x240;
    uVar3 = 0;
    bVar1 = uVar2 != 0;
    psVar4 = &DAT_00491f5e;
    while (bVar1) {
      uVar3 = uVar3 + 1;
      if (*psVar4 == sVar5) {
        return;
      }
      bVar1 = uVar3 < uVar2;
      psVar4 = psVar4 + 7;
    }
    (&DAT_00491f5e)[uVar2 * 7] = sVar5;
    memcpy(&DAT_00491f52 + uVar2 * 0xe,(void *)(param_2 + 0xf),0xc);
    FUN_0042df74(&DAT_00491f52 + (uint)DAT_00491f50 * 0xe);
    DAT_00491f50 = DAT_00491f50 + 1;
  }
  return;
}


