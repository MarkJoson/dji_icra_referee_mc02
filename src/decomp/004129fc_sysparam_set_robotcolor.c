/* 004129fc sysparam_set_robotcolor */

/* robot_color: robot color id persisted under the sysparam mutex */

void sysparam_set_robotcolor(undefined1 robot_color)

{
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  g_sysparam_dirty = 1;
  g_sysparam_robot_color = robot_color;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


