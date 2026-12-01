/* 00401ba8 FUN_00401ba8 */

undefined4 FUN_00401ba8(int *param_1,int param_2,int param_3)

{
  pthread_mutexattr_t apStack_10 [2];
  
  param_1[1] = param_2 + param_3 + -1;
  param_1[2] = param_3;
  *param_1 = param_2;
  param_1[4] = param_2;
  param_1[5] = param_2;
  param_1[3] = 0;
  pthread_mutexattr_init(apStack_10);
  pthread_mutexattr_settype(apStack_10,2);
  pthread_mutex_init((pthread_mutex_t *)(param_1 + 6),apStack_10);
  return 0;
}


