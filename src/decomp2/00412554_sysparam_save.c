/* 00412554 sysparam_save */

undefined4 sysparam_save(void)

{
  undefined4 uVar1;
  int iVar2;
  char cVar3;
  undefined1 auStack_70 [88];
  
  uVar1 = 0;
  if (DAT_0048a848 != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)&DAT_0048a830);
    param_read(0,1,auStack_70);
    iVar2 = memcmp(auStack_70,&DAT_0048a84c,0x54);
    uVar1 = 0;
    if (iVar2 != 0) {
      cVar3 = '\x04';
      uVar1 = 0;
      while (cVar3 = cVar3 + -1, cVar3 != '\0') {
        param_write(0,1,&DAT_0048a84c,0x54);
        param_read(0,1,auStack_70);
        iVar2 = memcmp(auStack_70,&DAT_0048a84c,0x54);
        if (iVar2 == 0) {
          DAT_0048a848 = '\0';
          break;
        }
        uVar1 = 0xffffffff;
      }
    }
    pthread_mutex_unlock((pthread_mutex_t *)&DAT_0048a830);
  }
  return uVar1;
}


