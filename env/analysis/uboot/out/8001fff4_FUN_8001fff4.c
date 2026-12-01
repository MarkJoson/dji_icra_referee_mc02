/* 8001fff4 FUN_8001fff4 */

undefined4 FUN_8001fff4(int param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  
  FUN_8001729c(DAT_8002abb4 + -0x6834,param_3);
  for (uVar2 = 0; uVar2 < param_4; uVar2 = uVar2 + uVar1) {
    uVar1 = (uint)*(ushort *)(param_1 + 0x18);
    if (uVar1 == 0) {
      trap(7);
    }
    uVar1 = uVar1 - (param_3 + 0x61000000U) % uVar1;
    if (param_4 - uVar2 <= uVar1) {
      uVar1 = param_4 - uVar2;
    }
    FUN_80020e40(*(undefined4 *)(param_1 + 0x14),uVar2 + param_3 + 0x61000000U,uVar1,param_2 + uVar2
                );
  }
  FUN_80017250(DAT_8002abb4 + -0x7a50);
  return 0;
}


