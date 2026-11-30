/* 004126cc sysparam_set_robottype */

/* robot_type: robot type id persisted under the sysparam mutex */

void sysparam_set_robottype(undefined1 robot_type)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_robot_type = robot_type;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


