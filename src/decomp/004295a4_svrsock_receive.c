/* 004295a4 svrsock_receive */

ssize_t svrsock_receive(void *param_1,size_t param_2,sockaddr *param_3)

{
  ssize_t sVar1;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_10 (*( socklen_t (*)[3] )( __frame + 0 ))
  local_10[0] = 0x10;
  if (DAT_004898b4 < 1) {
    sVar1 = -1;
  }
  else {
    sVar1 = recvfrom(DAT_004898b4,param_1,param_2,0,param_3,local_10);
  }
  return sVar1;
}


