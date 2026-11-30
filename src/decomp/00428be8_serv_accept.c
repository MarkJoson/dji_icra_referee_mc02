/* 00428be8 serv_accept */

int serv_accept(int param_1,__gid_t *param_2)

{
  char *__file;
  int __fd;
  int iVar1;
  time_t tVar2;
  int iVar3;
  int_u *piVar4;
  stat sStack_128;
  sockaddr asStack_90 [7];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_20 (*( socklen_t (*)[2] )( __frame + 0 ))
  __file = (char *)heap_malloc(0x6d);
  if (__file == (char *)0x0) {
    iVar1 = -1;
  }
  else {
    local_20[0] = 0x6e;
    __fd = accept(param_1,asStack_90,local_20);
    if (__fd < 0) {
      heap_free(__file);
      iVar1 = -2;
    }
    else {
      local_20[0] = local_20[0] - 2;
      memcpy(__file,asStack_90[0].sa_data,local_20[0]);
      __file[local_20[0]] = '\0';
      iVar1 = stat(__file,&sStack_128);
      if (iVar1 < 0) {
        iVar1 = -3;
      }
      else {
        iVar1 = -4;
        if (((sStack_128.st_nlink & 0xf000) == 0xc000) &&
           (iVar1 = -5, (sStack_128.st_nlink & 0x1ff) == 0x1c0)) {
          tVar2 = time((time_t *)0x0);
          iVar3 = tVar2 + -0x1e;
          if (sStack_128.st_atim.tv_nsec < iVar3) {
            iVar1 = -6;
          }
          else {
            iVar1 = -6;
            if ((iVar3 <= sStack_128.st_ctim.tv_nsec) && (iVar3 <= sStack_128.st_mtim.tv_nsec)) {
              if (param_2 != (__gid_t *)0x0) {
                *param_2 = sStack_128.st_gid;
              }
              unlink(__file);
              heap_free(__file);
              return __fd;
            }
          }
        }
      }
      piVar4 = __errno_location();
      iVar3 = *piVar4;
      close(__fd);
      heap_free(__file);
      *piVar4 = iVar3;
    }
  }
  return iVar1;
}


