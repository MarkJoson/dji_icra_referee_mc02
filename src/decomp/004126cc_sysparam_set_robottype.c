/* 004126cc sysparam_set_robottype */

void sysparam_set_robottype(undefined1 param_1)

{
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  DAT_0048a848 = 1;
  DAT_0048a85c = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


