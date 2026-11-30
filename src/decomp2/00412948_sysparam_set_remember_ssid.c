/* 00412948 sysparam_set_remember_ssid */

void sysparam_set_remember_ssid(char *param_1)

{
  int iVar1;
  
  iVar1 = strncmp(&DAT_0048a861,param_1,0x18);
  if (iVar1 == 0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  memset(&DAT_0048a861,0,0x18);
  strncpy(&DAT_0048a861,param_1,0x18);
  DAT_0048a878 = 0;
  DAT_0048a848 = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


