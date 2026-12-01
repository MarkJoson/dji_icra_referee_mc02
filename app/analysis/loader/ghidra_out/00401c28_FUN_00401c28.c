/* 00401c28 FUN_00401c28 */

size_t FUN_00401c28(int *param_1,void *param_2,size_t param_3)

{
  void *pvVar1;
  size_t __n;
  void *__dest;
  size_t local_20;
  
  if (param_2 == (void *)0x0) {
    return 0xffffffff;
  }
  if (param_1[2] == 0) {
    return 0;
  }
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
  __dest = (void *)param_1[5];
  pvVar1 = (void *)param_1[1];
  if (pvVar1 < __dest) {
    __dest = (void *)*param_1;
    param_1[5] = (int)__dest;
  }
  __n = param_1[2];
  if ((int)__n < (int)param_3) {
    local_20 = (int)pvVar1 + (1 - (int)__dest);
    if ((int)__n <= (int)local_20) goto LAB_00401c9e;
  }
  else {
    local_20 = (int)pvVar1 + (1 - (int)__dest);
    __n = param_3;
    if ((int)param_3 <= (int)local_20) {
LAB_00401c9e:
      memcpy(__dest,param_2,__n);
      param_1[5] = param_1[5] + __n;
      goto LAB_00401c86;
    }
  }
  memcpy(__dest,param_2,local_20);
  memcpy((void *)*param_1,(void *)((int)param_2 + local_20),__n - local_20);
  param_1[5] = *param_1 + (__n - local_20);
LAB_00401c86:
  param_1[2] = param_1[2] - __n;
  param_1[3] = param_1[3] + __n;
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
  return __n;
}


