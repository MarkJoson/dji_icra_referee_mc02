/* 0042dd34 robot_vtm_tab_init */
#define k_robot_vtm_tab_magic 0x5f23a123

void robot_vtm_tab_init(void)

{
  int read_ret;
  
  read_ret = param_read(0,0xc,&g_robot_vtm_tab);
  if (read_ret < 0) {
    robot_vtm_tab_update(&k_robot_vtm_default_table);
  }
  if (g_robot_vtm_tab_magic != k_robot_vtm_tab_magic) {
    robot_vtm_tab_update(&k_robot_vtm_default_table);
  }
  pthread_mutex_init((pthread_mutex_t *)&g_robot_vtm_tab_mutex,(pthread_mutexattr_t *)0x0);
  return;
}


