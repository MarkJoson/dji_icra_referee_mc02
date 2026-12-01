/* 004066a8 FUN_004066a8 */

undefined4 FUN_004066a8(uint param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined *__mutex;
  int local_18;
  
  puVar1 = PTR_DAT_00406700;
  if (*(ushort *)(PTR_DAT_00406700 + 8) == param_1) {
    local_18 = 1;
  }
  else if (*(ushort *)(PTR_DAT_00406700 + 0x10) == param_1) {
    local_18 = 2;
  }
  else if (*(ushort *)(PTR_DAT_00406700 + 0x18) == param_1) {
    local_18 = 3;
  }
  else {
    if (param_1 != *(ushort *)(PTR_DAT_00406700 + 0x20)) {
      return 1;
    }
    local_18 = 4;
  }
  pthread_mutex_lock((pthread_mutex_t *)PTR_DAT_00406704);
  __mutex = PTR_DAT_00406704;
  *(undefined4 *)(puVar1 + local_18 * 8 + 4) = param_2;
  pthread_mutex_unlock((pthread_mutex_t *)__mutex);
  return 0;
}


