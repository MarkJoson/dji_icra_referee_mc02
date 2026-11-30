/* 0044333c param_dalete_all */

undefined4 param_dalete_all(char *param_1)

{
  int __fd;
  undefined4 uVar1;
  char acStack_58 [72];
  
  if (param_1 == (char *)0x0) {
    param_1 = &DAT_01897890;
  }
  if (*(int_u *)(param_1 + 0x40) < 0) {
    uVar1 = 0xffffffff;
  }
  else {
    strcpy(acStack_58,param_1);
    strcat(acStack_58,"~");
    pthread_mutex_lock((pthread_mutex_t *)(param_1 + 0x44));
    ftruncate(*(int_u *)(param_1 + 0x40),0);
    lseek(*(int_u *)(param_1 + 0x40),0,0);
    uVar1 = *(undefined4 *)(param_1 + 0x40);
    __fd = open(acStack_58,0x102,0x1a4);
    if (-1 < __fd) {
      ftruncate(__fd,0);
      lseek(__fd,0,0);
      close(__fd);
    }
    pthread_mutex_unlock((pthread_mutex_t *)(param_1 + 0x44));
  }
  return uVar1;
}


