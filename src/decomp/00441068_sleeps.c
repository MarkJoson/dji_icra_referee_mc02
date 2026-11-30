/* 00441068 sleeps */

void sleeps(__time_t param_1)

{
  int iVar1;
  int_u *piVar2;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_18 (*( timeval * )( __frame + 0 ))
  local_18.tv_usec = 0;
  local_18.tv_sec = param_1;
  do {
    iVar1 = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&local_18);
    if (-1 < iVar1) {
      return;
    }
    piVar2 = __errno_location();
  } while (*piVar2 == 4);
  return;
}


