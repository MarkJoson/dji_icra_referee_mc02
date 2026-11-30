/* 00412680 sysparam_get_identity */

/* out_identity: 5-byte robot identity output buffer */

void sysparam_get_identity(void *out_identity)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  memcpy(out_identity,&g_sysparam_robot_type,5);
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


