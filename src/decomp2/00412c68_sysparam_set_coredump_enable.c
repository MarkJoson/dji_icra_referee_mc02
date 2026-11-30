/* 00412c68 sysparam_set_coredump_enable */

void sysparam_set_coredump_enable(char param_1)

{
  if (DAT_0048a89c == param_1) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  DAT_0048a848 = 1;
  DAT_0048a89c = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  sysparam_save();
  return;
}


