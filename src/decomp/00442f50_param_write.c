/* 00442f50 param_write */

int param_write(char *param_1,int param_2,void *param_3,size_t param_4)

{
  __off_t _Var1;
  ssize_t sVar2;
  int iVar3;
  __off_t _Var4;
  int iVar5;
  pthread_mutex_t *__mutex;
  char acStack_70 [68];
  unsigned char __pad16[16]; unsigned char __frame[80];
#define local_2c (*( __off_t * )( __frame + 0 ))
#define local_28 (*( int_u * )( __frame + 4 ))
#define local_24 (*( undefined4 * )( __frame + 8 ))

  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  if (param_2 == 0) {
    return -1;
  }
  if (param_1 == (char *)0x0) {
    param_1 = &DAT_01897890;
  }
  __mutex = (pthread_mutex_t *)(param_1 + 0x44);
  if (*(int_u *)(param_1 + 0x40) < 0) {
    return -1;
  }
  pthread_mutex_lock(__mutex);
  do {
    _Var1 = lseek(*(int_u *)(param_1 + 0x40),local_2c,0);
    if (_Var1 < 0) goto LAB_00443138;
    local_28 = 0;
    sVar2 = read(*(int_u *)(param_1 + 0x40),&local_2c,0xc);
    if (sVar2 == 0) {
      iVar5 = 0;
      if (param_4 == 0) goto LAB_004431b0;
      local_28 = param_4 + 0xc;
      local_2c = _Var1 + local_28;
      local_24 = param_2;
      write(*(int_u *)(param_1 + 0x40),&local_2c,0xc);
      goto LAB_00443074;
    }
  } while (local_24 != param_2);
  if (local_28 - 0xcU == param_4) {
    iVar3 = memcmp(acStack_70 + 0x50,param_3,param_4);
    iVar5 = 0;
    if (iVar3 == 0) goto LAB_004431b0;
    _Var1 = lseek(*(int_u *)(param_1 + 0x40),_Var1 + 0xc,0);
    if (-1 < _Var1) {
LAB_00443074:
      iVar5 = 0;
      write(*(int_u *)(param_1 + 0x40),param_3,param_4);
      goto LAB_004431b0;
    }
    goto LAB_00443138;
  }
  strcpy(acStack_70,param_1);
  strcat(acStack_70,"~");
  iVar5 = open(acStack_70,0x301,0x1a4);
  if (iVar5 == -1) {
LAB_004430c4:
    iVar5 = -1;
LAB_004431b0:
    pthread_mutex_unlock(__mutex);
    return iVar5 >> 0x1f;
  }
  _Var4 = lseek(*(int_u *)(param_1 + 0x40),0,0);
  if (-1 < _Var4) {
    FUN_00442d84(iVar5,*(undefined4 *)(param_1 + 0x40),_Var1);
    if (param_4 != 0) {
      local_28 = param_4 + 0xc;
      write(iVar5,&local_2c,0xc);
      write(iVar5,param_3,param_4);
    }
    _Var1 = lseek(*(int_u *)(param_1 + 0x40),local_2c,0);
    if (-1 < _Var1) {
      FUN_00442d84(iVar5,*(undefined4 *)(param_1 + 0x40),0xffffffff);
      close(iVar5);
      close(*(int_u *)(param_1 + 0x40));
      iVar5 = unlink(param_1);
      if ((iVar5 != 0) || (iVar5 = rename(acStack_70,param_1), iVar5 != 0)) goto LAB_004431b0;
      iVar3 = open(param_1,2,0x1a4);
      *(int_u *)(param_1 + 0x40) = iVar3;
      if (iVar3 != -1) {
        FUN_00442cc0(param_1);
        goto LAB_004431b0;
      }
      goto LAB_004430c4;
    }
  }
  close(iVar5);
LAB_00443138:
  pthread_mutex_unlock(__mutex);
  return -1;
}


