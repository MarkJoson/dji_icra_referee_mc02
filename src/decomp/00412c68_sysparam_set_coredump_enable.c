/* 00412c68 sysparam_set_coredump_enable */

/* enable: coredump enable flag compared and persisted */

void sysparam_set_coredump_enable(char enable)

{
  if (g_sysparam_coredump_enable == enable) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_coredump_enable = enable;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  sysparam_save();
  return;
}


