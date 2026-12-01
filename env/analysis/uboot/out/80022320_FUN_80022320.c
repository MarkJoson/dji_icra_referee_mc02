/* 80022320 FUN_80022320 */

uint FUN_80022320(byte *param_1,int param_2)

{
  uint uVar1;
  byte *pbVar2;
  
  uVar1 = 0;
  if (param_2 != 0) {
    pbVar2 = param_1 + param_2;
    uVar1 = 0xffffffff;
    for (; param_1 != pbVar2; param_1 = param_1 + 1) {
      uVar1 = *(uint *)(((*param_1 ^ uVar1) & 0xf) * 4 + DAT_8002abbc + 0x6ae0) ^
              (*param_1 ^ uVar1) >> 4;
      uVar1 = *(uint *)((uVar1 & 0xf) * 4 + DAT_8002abbc + 0x6ae0) ^ uVar1 >> 4;
    }
    uVar1 = ~uVar1;
  }
  return uVar1;
}


