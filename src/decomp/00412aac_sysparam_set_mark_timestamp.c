/* 00412aac sysparam_set_mark_timestamp */

undefined4 sysparam_set_mark_timestamp(int_u *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((param_1 == (int_u *)0x0) || (*param_1 != -0x1bf600a3)) {
    uVar2 = 0xffffffff;
  }
  else {
    iVar1 = memcmp(&DAT_0048a881,param_1,0x15);
    uVar2 = 0;
    if (iVar1 != 0) {
      pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
      memcpy(&DAT_0048a881,param_1,0x15);
      DAT_0048a848 = 1;
      pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
      uVar2 = 0;
    }
  }
  return uVar2;
}


