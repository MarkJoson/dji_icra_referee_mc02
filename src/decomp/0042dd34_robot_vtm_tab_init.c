/* 0042dd34 robot_vtm_tab_init */

void robot_vtm_tab_init(void)

{
  int iVar1;
  
  iVar1 = param_read(0,0xc,&DAT_00491e68);
  if (iVar1 < 0) {
    robot_vtm_tab_update(&DAT_0044ace4);
  }
  if (DAT_00491ea8 != 0x5f23a123) {
    robot_vtm_tab_update(&DAT_0044ace4);
  }
  pthread_mutex_init((pthread_mutex_t *)&DAT_00491e50,(pthread_mutexattr_t *)0x0);
  return;
}


