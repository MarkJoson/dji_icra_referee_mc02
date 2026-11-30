/* 004294ec svrsock_send_rm_log */

ssize_t svrsock_send_rm_log(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (DAT_004898b4 < 1) {
    return -1;
  }
  sVar1 = sendto(DAT_004898b4,param_1,param_2,0,(sockaddr *)&DAT_004916f0,0x10);
  return sVar1;
}


