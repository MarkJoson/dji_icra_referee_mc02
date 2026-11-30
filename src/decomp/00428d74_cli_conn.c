/* 00428d74 cli_conn */

int cli_conn(char *param_1)

{
  bool bVar1;
  size_t sVar2;
  int_u *piVar3;
  int __fd;
  __pid_t param3;
  int iVar4;
  int iVar5;
  unsigned char __pad16[16]; unsigned char __frame[232];
#define local_f8 (*( sockaddr (*)[7] )( __frame + 0 ))
#define local_88 (*( sockaddr (*)[7] )( __frame + 112 ))

  sVar2 = strlen(param_1);
  if (sVar2 < 0x6c) {
    __fd = socket(1,2,0);
    if (-1 < __fd) {
      memset(local_88,0,0x6e);
      local_88[0].sa_family = 1;
      param3 = getpid();
      sprintf(local_88[0].sa_data,"%s%05ld","/tmp/",param3);
      sVar2 = strlen(local_88[0].sa_data);
      unlink(local_88[0].sa_data);
      iVar4 = bind(__fd,local_88,sVar2 + 2);
      if (iVar4 < 0) {
        bVar1 = false;
        iVar4 = -2;
      }
      else {
        iVar4 = chmod(local_88[0].sa_data,0x1c0);
        if (iVar4 < 0) {
          bVar1 = true;
          iVar4 = -3;
        }
        else {
          memset(local_f8,0,0x6e);
          local_f8[0].sa_family = 1;
          strcpy(local_f8[0].sa_data,param_1);
          sVar2 = strlen(param_1);
          iVar4 = connect(__fd,local_f8,sVar2 + 2);
          if (-1 < iVar4) {
            return __fd;
          }
          bVar1 = true;
          iVar4 = -4;
        }
      }
      piVar3 = __errno_location();
      iVar5 = *piVar3;
      close(__fd);
      if (bVar1) {
        unlink(local_88[0].sa_data);
      }
      *piVar3 = iVar5;
      return iVar4;
    }
  }
  else {
    piVar3 = __errno_location();
    *piVar3 = 0x4e;
  }
  return -1;
}


