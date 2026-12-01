/* 0040664c FUN_0040664c */

undefined2 FUN_0040664c(undefined4 param_1)

{
  undefined *puVar1;
  undefined *__mutex;
  undefined2 uVar2;
  int local_18;
  
  puVar1 = PTR_DAT_004066a0;
  if (*(short *)(PTR_DAT_004066a0 + 8) == 0) {
    uVar2 = 1;
    local_18 = 1;
  }
  else if (*(short *)(PTR_DAT_004066a0 + 0x10) == 0) {
    uVar2 = 2;
    local_18 = 2;
  }
  else if (*(short *)(PTR_DAT_004066a0 + 0x18) == 0) {
    uVar2 = 3;
    local_18 = 3;
  }
  else {
    if (*(short *)(PTR_DAT_004066a0 + 0x20) != 0) {
      return 0;
    }
    uVar2 = 4;
    local_18 = 4;
  }
  pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_004066a4);
  __mutex = PTR_DAT_004066a4;
  *(undefined2 *)(puVar1 + local_18 * 8) = uVar2;
  *(undefined4 *)((int)(puVar1 + local_18 * 8) + 4) = param_1;
  pthread_mutex_unlock((pthread_mutex_t *)__mutex);
  return uVar2;
}


