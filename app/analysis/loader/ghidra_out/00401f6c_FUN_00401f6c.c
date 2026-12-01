/* 00401f6c FUN_00401f6c */

void FUN_00401f6c(int *param_1)

{
  int iVar1;
  
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
  iVar1 = *param_1;
  param_1[2] = (param_1[1] - iVar1) + 1;
  param_1[4] = iVar1;
  param_1[3] = 0;
  param_1[5] = iVar1;
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
  return;
}


