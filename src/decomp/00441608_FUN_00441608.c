extern void dbgv(const char*,unsigned);
/* 00441608 FUN_00441608 */

undefined4 FUN_00441608(int_u *param_1,undefined4 param_2,int param_3)

{

  int iVar1;
  undefined4 *puVar2;
  pthread_mutex_t *__mutex;
  undefined4 uVar3;
  
  if (param_1 == (int_u *)0x0) {
    return 0xfffffffe;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_01893720);
  iVar1 = FUN_004415d0(param_2);
  if (iVar1 == 0) {
    puVar2 = (undefined4 *)heap_malloc(0x28);
    if (puVar2 != (undefined4 *)0x0) {
      __mutex = (pthread_mutex_t *)heap_malloc(0x18);
      puVar2[9] = &__mutex->__data;
      if (__mutex != (pthread_mutex_t *)0x0) {
        pthread_mutex_init(__mutex,(pthread_mutexattr_t *)0x0);
        MemPoolInit(puVar2 + 7,0,0,param_3 + 0x17U & 0xfffffffc);
        puVar2[1] = param_2;
        puVar2[3] = 0;
        puVar2[4] = 0;
        puVar2[2] = param_3;
        puVar2[6] = 0;
        *puVar2 = DAT_01893738;
        DAT_01893738 = puVar2;
        *param_1 = (int)puVar2;
        goto LAB_004416e4;
      }
      heap_free(puVar2);
    }
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_01893720);
    uVar3 = 0xffffffff;
  }
  else {
    *param_1 = iVar1;
LAB_004416e4:
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_01893720);
    uVar3 = 0;
  }
  return uVar3;
}


