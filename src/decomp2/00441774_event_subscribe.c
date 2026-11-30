/* 00441774 event_subscribe */

undefined4
event_subscribe(int param_1,undefined4 param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  pthread_mutex_t *__mutex;
  int local_28 [2];
  
  local_28[0] = FUN_004415d0(param_2);
  if ((local_28[0] != 0) || (FUN_00441608(local_28,param_2,param_3), local_28[0] != 0)) {
    if (local_28[0] == 0) {
      return 0;
    }
    __mutex = *(pthread_mutex_t **)(local_28[0] + 0x24);
    puVar1 = (undefined4 *)heap_malloc(8);
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = 0;
      puVar1[1] = param_1;
      puVar2 = (undefined4 *)heap_malloc(0xc);
      if (puVar2 != (undefined4 *)0x0) {
        *puVar2 = 0;
        puVar2[1] = param_2;
        if (*(int *)(param_1 + 8) == 0) {
          puVar2[2] = param_5;
          *puVar2 = *(undefined4 *)(param_1 + 0xc);
          *(undefined4 **)(param_1 + 0xc) = puVar2;
          pthread_mutex_lock(__mutex);
          if (param_4 != 0) {
            *(int *)(local_28[0] + 0xc) = *(int *)(local_28[0] + 0xc) + param_4;
          }
          *puVar1 = *(undefined4 *)(local_28[0] + 0x18);
          *(undefined4 **)(local_28[0] + 0x18) = puVar1;
          *(int *)(local_28[0] + 0x14) = *(int *)(local_28[0] + 0x14) + 1;
          pthread_mutex_unlock(__mutex);
          return 0;
        }
        if (*(int *)(param_1 + 8) == 1) {
          iVar3 = heap_malloc(param_3 + 0x14);
          puVar2[2] = iVar3;
          if (iVar3 == 0) {
            return 0xffffffff;
          }
          *puVar2 = *(undefined4 *)(param_1 + 0xc);
          *(undefined4 **)(param_1 + 0xc) = puVar2;
          pthread_mutex_lock(__mutex);
          *puVar1 = *(undefined4 *)(local_28[0] + 0x18);
          *(undefined4 **)(local_28[0] + 0x18) = puVar1;
          *(int *)(local_28[0] + 0x14) = *(int *)(local_28[0] + 0x14) + 1;
          *(int *)(local_28[0] + 0x10) = *(int *)(local_28[0] + 0x10) + 1;
          *(int *)(local_28[0] + 0xc) = *(int *)(local_28[0] + 0xc) + 1;
          pthread_mutex_unlock(__mutex);
        }
        return 0;
      }
    }
  }
  return 0xffffffff;
}


