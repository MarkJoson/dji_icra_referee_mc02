/* 00440f50 sleepus */

/* WARNING: Removing unreachable block (ram,0x00440f60) */

void sleepus(uint param_1)

{
  int iVar1;
  int *piVar2;
  timeval local_18;
  
  local_18.tv_sec = param_1 / 1000000;
  local_18.tv_usec = param_1 % 1000000;
  do {
    iVar1 = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&local_18);
    if (-1 < iVar1) {
      return;
    }
    piVar2 = __errno_location();
  } while (*piVar2 == 4);
  return;
}


