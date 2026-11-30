/* 0044121c sleepus_until */

void sleepus_until(undefined4 param_1,int_u *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = get_timediff_us(param_1,param_2);
  sleepus(param_3 - iVar1 & ~(param_3 - iVar1) >> 0x1f);
  get_systemtime(param_1,param_2);
  return;
}


