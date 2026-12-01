/* 00407df4 FUN_00407df4 */

ssize_t FUN_00407df4(void *param_1,size_t param_2)

{
  undefined *__readfds;
  undefined *puVar1;
  uint uVar2;
  ssize_t sVar3;
  int __fd;
  uint *puVar4;
  
  puVar1 = PTR_DAT_00407e68;
  __readfds = PTR_DAT_00407e64;
  if (param_1 == (void *)0x0) {
    printf(PTR_s_buf_is_NULL_00407e70);
    sVar3 = -1;
  }
  else if (param_2 == 0) {
    printf(PTR_s_len_is_illegal_00407e6c);
    sVar3 = -1;
  }
  else {
    memset(PTR_DAT_00407e64,0,0x80);
    uVar2 = *(uint *)puVar1;
    puVar4 = (uint *)(__readfds + (uVar2 >> 5) * 4);
    *puVar4 = *puVar4 | 1 << (uVar2 & 0x1f);
    select(uVar2 + 1,(fd_set *)__readfds,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
    __fd = *(int *)puVar1;
    if (__fd < 0) {
      return -1;
    }
    sVar3 = read(__fd,param_1,param_2);
  }
  return sVar3;
}


