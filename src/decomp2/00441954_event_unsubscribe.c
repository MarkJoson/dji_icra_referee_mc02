/* 00441954 event_unsubscribe */

undefined4 event_unsubscribe(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  pthread_mutex_t *__mutex;
  
  iVar1 = FUN_004415d0(param_2);
  if (iVar1 == 0) {
    uVar3 = 0xfffffffd;
  }
  else {
    piVar4 = (int *)(param_1 + 0xc);
    while (piVar2 = (int *)*piVar4, piVar2 != (int *)0x0) {
      if (piVar2[1] == param_2) {
        if (*(int *)(param_1 + 8) == 1) {
          heap_free(piVar2[2]);
        }
        iVar5 = *(int *)*piVar4;
        heap_free();
        *piVar4 = iVar5;
        break;
      }
      piVar4 = piVar2;
    }
    __mutex = *(pthread_mutex_t **)(iVar1 + 0x24);
    pthread_mutex_lock(__mutex);
    piVar4 = (int *)(iVar1 + 0x18);
    while (piVar2 = (int *)*piVar4, piVar2 != (int *)0x0) {
      if (piVar2[1] == param_1) {
        iVar5 = *piVar2;
        heap_free();
        *piVar4 = iVar5;
        *(int *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + -1;
        uVar3 = 0;
        goto LAB_00441a4c;
      }
      piVar4 = piVar2;
    }
    uVar3 = 0xfffffffc;
LAB_00441a4c:
    pthread_mutex_unlock(__mutex);
  }
  return uVar3;
}


