/* 00441ed4 event_msg_get_last */

undefined4 event_msg_get_last(int param_1,int param_2,void *param_3,undefined4 *param_4)

{
  int_u *piVar1;
  undefined4 uVar2;
  int iVar3;
  pthread_mutex_t *__mutex;
  
  if (param_3 == (void *)0x0) {
    uVar2 = 0xfffffffe;
  }
  else {
    for (piVar1 = *(int_u **)(param_1 + 0xc); piVar1 != (int_u *)0x0; piVar1 = (int_u *)*piVar1) {
      if (piVar1[1] == param_2) {
        iVar3 = piVar1[2];
        if (iVar3 == 0) {
          return 0xfffffffc;
        }
        if (*(int_u *)(iVar3 + 4) == 0) {
          return 0xfffffffd;
        }
        __mutex = *(pthread_mutex_t **)(param_1 + 0x10);
        pthread_mutex_lock(__mutex);
        memcpy(param_3,(void *)(iVar3 + 0x14),*(size_t *)(*(int_u *)(iVar3 + 4) + 8));
        if (param_4 != (undefined4 *)0x0) {
          *param_4 = *(undefined4 *)(iVar3 + 8);
          param_4[1] = *(undefined4 *)(iVar3 + 0xc);
        }
        pthread_mutex_unlock(__mutex);
        return 0;
      }
    }
    uVar2 = 0xfffffffc;
  }
  return uVar2;
}


