/* 004431f8 param_read */

int param_read(undefined *param_1,int param_2,void *param_3)

{
  __off_t _Var1;
  ssize_t sVar2;
  size_t sVar3;
  size_t __n;
  int iVar4;
  size_t __nbytes;
  pthread_mutex_t *__mutex;
  undefined1 auStack_228 [512];
  __off_t local_28;
  int local_24;
  int local_20;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  if (param_1 == (undefined *)0x0) {
    param_1 = &DAT_01897890;
  }
  __mutex = (pthread_mutex_t *)(param_1 + 0x44);
  if (*(int *)(param_1 + 0x40) < 0) {
    iVar4 = -1;
  }
  else {
    pthread_mutex_lock(__mutex);
    do {
      _Var1 = lseek(*(int *)(param_1 + 0x40),local_28,0);
      if (_Var1 < 0) {
        pthread_mutex_unlock(__mutex);
        return -1;
      }
      sVar2 = read(*(int *)(param_1 + 0x40),&local_28,0xc);
      if (sVar2 < 1) {
        iVar4 = -1;
        goto LAB_00443308;
      }
    } while (local_20 != param_2);
    if (param_3 != (void *)0x0) {
      __nbytes = local_24 - 0xc;
      do {
        sVar3 = read(*(int *)(param_1 + 0x40),auStack_228,__nbytes);
        if ((int)sVar3 < 1) break;
        __n = sVar3;
        if ((int)__nbytes < (int)sVar3) {
          __n = __nbytes;
        }
        __nbytes = __nbytes - sVar3;
        memcpy(param_3,auStack_228,__n);
        param_3 = (void *)((int)param_3 + sVar3);
      } while (0 < (int)__nbytes);
    }
    iVar4 = local_24 + -0xc;
LAB_00443308:
    pthread_mutex_unlock(__mutex);
  }
  return iVar4;
}


