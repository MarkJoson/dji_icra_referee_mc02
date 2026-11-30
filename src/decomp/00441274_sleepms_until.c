/* 00441274 sleepms_until */

void sleepms_until(undefined4 param_1,int_u *param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = get_timediff_us(param_1,param_2);
  uVar2 = param_3 * 1000 - iVar1;
  sleepus(uVar2 & (int)~uVar2 >> 0x1f);
  get_systemtime(param_1,param_2);
  return;
}


