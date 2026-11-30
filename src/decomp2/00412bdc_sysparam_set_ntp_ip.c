/* 00412bdc sysparam_set_ntp_ip */

void sysparam_set_ntp_ip(int param_1)

{
  if (param_1 == DAT_0048a898) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
  DAT_0048a848 = 1;
  DAT_0048a898 = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  sysparam_save();
  return;
}


