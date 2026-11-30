/* 00412bdc sysparam_set_ntp_ip */

/* ntp_ip: NTP server address compared and persisted */

void sysparam_set_ntp_ip(int ntp_ip)

{
  if (ntp_ip == g_sysparam_ntp_ip) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_ntp_ip = ntp_ip;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  sysparam_save();
  return;
}


