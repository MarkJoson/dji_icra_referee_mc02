/* 00428ad0 serv_listen */

int serv_listen(char *param_1,int param_2)

{
  size_t sVar1;
  int_u *piVar2;
  int __fd;
  int iVar3;
  int iVar4;
  unsigned char __pad16[16]; unsigned char __frame[120];
#define local_88 (*( sockaddr (*)[7] )( __frame + 0 ))
  sVar1 = strlen(param_1);
  if (sVar1 < 0x6c) {
    __fd = socket(1,2,0);
    if (__fd < 0) {
      iVar3 = -2;
    }
    else {
      unlink(param_1);
      memset(local_88,0,0x6e);
      local_88[0].sa_family = 1;
      strcpy(local_88[0].sa_data,param_1);
      sVar1 = strlen(param_1);
      iVar3 = bind(__fd,local_88,sVar1 + 2);
      if (iVar3 < 0) {
        perror("kk");
        iVar3 = -3;
      }
      else {
        iVar3 = listen(__fd,param_2);
        if (-1 < iVar3) {
          return __fd;
        }
        iVar3 = -4;
      }
      piVar2 = __errno_location();
      iVar4 = *piVar2;
      close(__fd);
      *piVar2 = iVar4;
    }
  }
  else {
    piVar2 = __errno_location();
    *piVar2 = 0x4e;
    iVar3 = -1;
  }
  return iVar3;
}


