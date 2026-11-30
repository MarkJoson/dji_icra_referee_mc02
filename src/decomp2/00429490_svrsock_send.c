/* 00429490 svrsock_send */

ssize_t svrsock_send(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (DAT_004898b4 < 1) {
    return -1;
  }
  sVar1 = sendto(DAT_004898b4,param_1,param_2,0,(sockaddr *)&DAT_00491730,0x10);
  return sVar1;
}


