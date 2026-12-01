/* 0040744c FUN_0040744c */

ssize_t FUN_0040744c(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  int param1;
  
  if (param_1 == (void *)0x0) {
    printf(PTR_s_msg_is_NULL_004074b0);
    sVar1 = -1;
  }
  else if (param_2 == 0) {
    printf(PTR_s_len_is_illegal_004074ac);
    sVar1 = -1;
  }
  else {
    param1 = *(int *)PTR_DAT_004074a0;
    if (param1 < 1) {
      printf(PTR_s_svrsock_send_fd__d__invail_004074a8,param1);
      return -1;
    }
    sVar1 = sendto(param1,param_1,param_2,0,(sockaddr *)PTR_DAT_004074a4,0x10);
  }
  return sVar1;
}


