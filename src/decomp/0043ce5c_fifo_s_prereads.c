/* 0043ce5c fifo_s_prereads */

size_t fifo_s_prereads(int_u *param_1,void *param_2,int param_3,size_t param_4)

{
  int iVar1;
  size_t sVar2;
  void *__src;
  size_t __n;
  pthread_mutex_t *__mutex;
  void *pvVar3;
  size_t __n_00;
  
  if (param_1 == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x200);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((param_2 == (void *)0x0) || (param_1[3] == 0)) || (param_1[3] <= param_3)) {
    sVar2 = 0xffffffff;
  }
  else {
    __mutex = (pthread_mutex_t *)(param_1 + 6);
    pthread_mutex_lock(__mutex);
    iVar1 = param_1[3];
    if ((iVar1 == 0) || (iVar1 <= param_3)) {
      pthread_mutex_unlock(__mutex);
      sVar2 = 0xffffffff;
    }
    else {
      pvVar3 = (void *)param_1[1];
      __src = (void *)(param_1[4] + param_3);
      if (pvVar3 < __src) {
        __src = (void *)((int)__src + *param_1 + (-1 - (int)pvVar3));
      }
      sVar2 = iVar1 - param_3;
      if ((int)param_4 < iVar1 - param_3) {
        sVar2 = param_4;
      }
      __n_00 = (int)pvVar3 + (1 - (int)__src);
      __n = sVar2;
      if ((int)__n_00 < (int)sVar2) {
        memcpy(param_2,__src,__n_00);
        __src = (void *)*param_1;
        param_2 = (void *)((int)param_2 + __n_00);
        __n = sVar2 - __n_00;
      }
      memcpy(param_2,__src,__n);
      pthread_mutex_unlock(__mutex);
    }
  }
  return sVar2;
}


