/* 00401d48 FUN_00401d48 */

int FUN_00401d48(undefined4 *param_1)

{
  char cVar1;
  char *pcVar2;
  
  pthread_mutex_lock((pthread_mutex_t *)(param_1 + 6));
  pcVar2 = (char *)param_1[4];
  if ((char *)param_1[1] < pcVar2) {
    pcVar2 = (char *)*param_1;
    param_1[4] = pcVar2;
  }
  cVar1 = *pcVar2;
  param_1[4] = pcVar2 + 1;
  param_1[2] = param_1[2] + 1;
  param_1[3] = param_1[3] + -1;
  pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 6));
  return (int)cVar1;
}


