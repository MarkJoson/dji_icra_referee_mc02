/* 0043a000 get_rootfs_version */
/* Renamed: param_1 -> version_out, param_2 -> version_len, iVar1 -> popen_result, acStack_30 -> version_buf */

int get_rootfs_version(char *version_out,size_t version_len)

{
  int popen_result;
  char version_buf [32];
  
  memset(version_buf,0,0x20);
  popen_result = get_popen_result("fw_printenv | grep firmware_version | awk -F = \'{print $2}\'",
                           version_buf,0x20,1);
  if (popen_result != 0) {
    strncpy(version_out,version_buf,version_len);
  }
  return popen_result;
}


