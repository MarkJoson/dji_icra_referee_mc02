/* 0042dc70 robot_vtm_tab_update */

void robot_vtm_tab_update(undefined *param_1)

{
  int iVar1;
  
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_0044ace4;
  }
  iVar1 = memcmp(param_1,&DAT_00491e68,0x3f);
  if ((iVar1 == 0) && (DAT_00491ea8 == 0x5f23a123)) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_00491e50);
  memcpy(&DAT_00491e68,param_1,0x3f);
  DAT_00491ea8 = 0x5f23a123;
  param_write(0,0xc,&DAT_00491e68,0x44);
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_00491e50);
  return;
}


