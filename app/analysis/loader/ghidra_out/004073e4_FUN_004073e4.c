/* 004073e4 FUN_004073e4 */

ssize_t FUN_004073e4(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  int param1;
  sockaddr sStack_20;
  socklen_t local_10 [3];
  
  if (param_1 == (void *)0x0) {
    printf(PTR_s_msg_is_NULL_00407448);
    sVar1 = -1;
  }
  else if (param_2 == 0) {
    printf(PTR_s_len_is_illegal_00407444);
    sVar1 = -1;
  }
  else {
    local_10[0] = 0x10;
    param1 = *(int *)PTR_DAT_0040743c;
    if (param1 < 1) {
      printf(PTR_s_svrsock_receive_fd__d__invail_00407440,param1);
      return -1;
    }
    sVar1 = recvfrom(param1,param_1,param_2,0,&sStack_20,local_10);
  }
  return sVar1;
}


