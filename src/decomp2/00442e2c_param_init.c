/* 00442e2c param_init */

int param_init(char *param_1,void *param_2,size_t param_3)

{
  int iVar1;
  int iVar2;
  char acStack_58 [72];
  
  if (param_1 == (char *)0x0) {
    param_1 = &DAT_01897890;
  }
  if (param_2 == (void *)0x0) {
    strncpy(param_1,"/etc/robomaster/config/param.dat",0x40);
  }
  else if ((int)param_3 < 0x40) {
    memcpy(param_1,param_2,param_3);
    *(undefined1 *)((int)param_2 + param_3) = 0;
  }
  else {
    memcpy(param_1,param_2,0x40);
    *(undefined1 *)((int)param_2 + 0x3f) = 0;
  }
  iVar1 = open(param_1,0x102,0x1a4);
  *(int *)(param_1 + 0x40) = iVar1;
  iVar2 = -1;
  if (iVar1 < 0) {
    strcpy(acStack_58,param_1);
    strcat(acStack_58,"~");
    iVar2 = rename(acStack_58,param_1);
    if (iVar2 == 0) {
      iVar1 = open(param_1,0x102,0x1a4);
      *(int *)(param_1 + 0x40) = iVar1;
      if (iVar1 == -1) {
        return -1;
      }
    }
  }
  FUN_00442cc0(param_1);
  iVar1 = pthread_mutex_init((pthread_mutex_t *)(param_1 + 0x44),(pthread_mutexattr_t *)0x0);
  if (iVar1 != 0) {
    iVar2 = -1;
  }
  return iVar2;
}


