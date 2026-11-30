/* 0043a000 get_rootfs_version */

int get_rootfs_version(char *param_1,size_t param_2)

{
  int iVar1;
  char acStack_30 [32];
  
  memset(acStack_30,0,0x20);
  iVar1 = get_popen_result("fw_printenv | grep firmware_version | awk -F = \'{print $2}\'",
                           acStack_30,0x20,1);
  if (iVar1 != 0) {
    strncpy(param_1,acStack_30,param_2);
  }
  return iVar1;
}


