/* 0043da40 heap_malloc */

/* WARNING: Removing unreachable block (ram,0x0043dad4) */

int heap_malloc(uint param_1)

{
  uint uVar1;
  undefined *puVar2;
  undefined *puVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  
  if (DAT_00492ec8 == '\0') {
    DAT_00492ec8 = '\x01';
    pthread_mutex_init((pthread_mutex_t *)mem_mutex,(pthread_mutexattr_t *)0x0);
  }
  pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
  if (DAT_00492ebc == (int *)0x0) {
    DAT_00492ec0 = (int *)&DAT_00492ed0;
    DAT_00492ec4 = 0;
    DAT_00492eb4 = &DAT_013ffff0;
    DAT_01892ec4 = 0;
    DAT_01892ec0 = 0;
    DAT_00492ed4 = &DAT_013ffff0;
    DAT_00492ed0 = &DAT_01892ec0;
    DAT_00492ebc = &DAT_01892ec0;
    DAT_00492eb0 = 0x80000000;
    DAT_00492eb8 = DAT_00492eb4;
  }
  puVar2 = DAT_00492eb8;
  uVar1 = DAT_00492eb0;
  iVar6 = 0;
  if (((param_1 & DAT_00492eb0) == 0) && (puVar3 = (undefined *)(param_1 + 8), param_1 != 0)) {
    if (((uint)puVar3 & 7) != 0) {
      puVar3 = (undefined *)(((uint)puVar3 & 0xfffffff8) + 8);
    }
    iVar6 = 0;
    if ((puVar3 != (undefined *)0x0) && (puVar3 <= DAT_00492eb8)) {
      piVar4 = (int *)&DAT_00492ec0;
      piVar5 = DAT_00492ec0;
      while (((undefined *)piVar5[1] < puVar3 && ((int *)*piVar5 != (int *)0x0))) {
        piVar4 = piVar5;
        piVar5 = (int *)*piVar5;
      }
      iVar6 = 0;
      if (piVar5 != DAT_00492ebc) {
        iVar6 = *piVar4;
        *piVar4 = *piVar5;
        iVar6 = iVar6 + 8;
        if (0x10 < (uint)(piVar5[1] - (int)puVar3)) {
          *(int *)((int)piVar5 + (int)(puVar3 + 4)) = piVar5[1] - (int)puVar3;
          piVar5[1] = (int)puVar3;
          FUN_0043d9a0();
        }
        DAT_00492eb8 = puVar2 + -piVar5[1];
        if (DAT_00492eb8 < DAT_00492eb4) {
          DAT_00492eb4 = DAT_00492eb8;
        }
        piVar5[1] = piVar5[1] | uVar1;
        *piVar5 = 0;
      }
    }
  }
  pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
  return iVar6;
}


