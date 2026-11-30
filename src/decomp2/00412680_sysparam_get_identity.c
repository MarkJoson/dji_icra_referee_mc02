/* 00412680 sysparam_get_identity */

void sysparam_get_identity(void *param_1)

{
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  memcpy(param_1,&DAT_0048a85c,5);
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


