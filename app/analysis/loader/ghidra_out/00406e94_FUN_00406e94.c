/* 00406e94 FUN_00406e94 */

ssize_t FUN_00406e94(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  int param1;
  
  param1 = *(int *)(PTR_DAT_00406ebc + 4);
  if (param1 < 1) {
    printf(PTR_s_com_usb_write_fd_invail__d__00406ec0,param1);
    sVar1 = -1;
  }
  else {
    sVar1 = write(param1,param_1,param_2);
  }
  return sVar1;
}


