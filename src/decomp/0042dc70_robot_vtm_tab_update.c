/* 0042dc70 robot_vtm_tab_update */
#define k_robot_vtm_tab_magic 0x5f23a123
#define k_robot_vtm_flash_size 0x44
#define k_robot_vtm_tab_size 0x3f

void robot_vtm_tab_update(undefined *vtm_table)

{
  int cmp_ret;
  
  if (vtm_table == (undefined *)0x0) {
    vtm_table = &k_robot_vtm_default_table;
  }
  cmp_ret = memcmp(vtm_table,&g_robot_vtm_tab,k_robot_vtm_tab_size);
  if ((cmp_ret == 0) && (g_robot_vtm_tab_magic == k_robot_vtm_tab_magic)) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_robot_vtm_tab_mutex);
  memcpy(&g_robot_vtm_tab,vtm_table,k_robot_vtm_tab_size);
  g_robot_vtm_tab_magic = k_robot_vtm_tab_magic;
  param_write(0,0xc,&g_robot_vtm_tab,k_robot_vtm_flash_size);
  pthread_mutex_unlock((pthread_mutex_t *)&g_robot_vtm_tab_mutex);
  return;
}


