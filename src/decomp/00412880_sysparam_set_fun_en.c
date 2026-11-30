/* 00412880 sysparam_set_fun_en */

void sysparam_set_fun_en(uint param_1,char param_2)

{
  uint uVar1;
  
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  uVar1 = 1 << (param_1 & 0x1f);
  if (param_2 == '\0') {
    DAT_0048a87c = ~uVar1 & DAT_0048a87c;
  }
  else {
    DAT_0048a87c = uVar1 | DAT_0048a87c;
  }
  DAT_0048a848 = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


