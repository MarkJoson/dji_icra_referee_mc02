/* 00439944 wifi_get_mac */

undefined4 wifi_get_mac(void *param_1)

{
  undefined4 uVar1;
  int __fd;
  int iVar2;
  char acStack_30 [18];
  undefined1 auStack_1e [14];
  
  if ((param_1 == (void *)0x0) || (__fd = socket(2,1,0), __fd < 0)) {
    uVar1 = 0xffffffff;
  }
  else {
    memset(acStack_30,0,0x20);
    strcpy(acStack_30,"wlan0");
    iVar2 = ioctl(__fd,0x8927,acStack_30);
    uVar1 = 0xffffffff;
    if (-1 < iVar2) {
      uVar1 = 0;
      memcpy(param_1,auStack_1e,6);
    }
    close(__fd);
  }
  return uVar1;
}


