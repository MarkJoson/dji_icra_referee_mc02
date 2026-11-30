/* 004129fc sysparam_set_robotcolor */

void sysparam_set_robotcolor(undefined1 param_1)

{
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  DAT_0048a848 = 1;
  DAT_0048a880 = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  return;
}


