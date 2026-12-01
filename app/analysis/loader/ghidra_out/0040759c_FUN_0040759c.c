/* 0040759c FUN_0040759c */

undefined4 FUN_0040759c(void *param_1)

{
  int __fd;
  int iVar1;
  undefined4 uVar2;
  undefined4 local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  ushort local_18;
  
  if (param_1 == (void *)0x0) {
    puts(PTR_s_addr_is_null_00407624);
    uVar2 = 0xffffffff;
  }
  else {
    __fd = socket(2,1,0);
    if (__fd < 0) {
      puts(PTR_s_create_socket_failed__00407620);
      uVar2 = 0xffffffff;
    }
    else {
      local_30 = 0;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = 0;
      local_1c = 0;
      local_38 = *(undefined4 *)PTR_DAT_0040761c;
      local_18 = *(ushort *)(PTR_DAT_0040761c + 4);
      local_34 = (uint)local_18 << 0x10;
      iVar1 = ioctl(__fd,0x8927,&local_38);
      if (iVar1 < 0) {
        uVar2 = 0xffffffff;
      }
      else {
        uVar2 = 0;
        memcpy(param_1,(void *)((int)&local_28 + 2),6);
      }
      close(__fd);
    }
  }
  return uVar2;
}


