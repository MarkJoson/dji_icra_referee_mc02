/* 80013620 FUN_80013620 */

uint FUN_80013620(char *param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  
  if (*param_1 == '*') {
    puVar1 = (uint *)FUN_80022c74(param_1 + 1,0,0x10);
    uVar2 = *puVar1;
  }
  else {
    uVar2 = FUN_80022c74(param_1,0,0x10);
  }
  if ((int)param_2 < 4) {
    uVar2 = uVar2 & (1 << ((param_2 & 3) << 3)) - 1U;
  }
  return uVar2;
}


