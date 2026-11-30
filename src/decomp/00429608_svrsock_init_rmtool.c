/* 00429608 svrsock_init_rmtool */

int svrsock_init_rmtool(void)

{
  int iVar1;
  
  DAT_004898b0 = socket(2,1,0);
  if (-1 < DAT_004898b0) {
    DAT_00491700 = 2;
    DAT_00491704 = 0;
    DAT_00491708 = 0;
    DAT_0049170c = 0;
    DAT_00491702 = 0xea61;
    iVar1 = FUN_00429140(DAT_004898b0);
    if (iVar1 < 0) {
      return -1;
    }
    iVar1 = bind(DAT_004898b0,(sockaddr *)&DAT_00491700,0x10);
    if (-1 < iVar1) {
      DAT_00491710 = 2;
      DAT_00491712 = 0xf30e;
      DAT_00491714 = 0;
      DAT_00491718 = 0;
      DAT_0049171c = 0;
      iVar1 = inet_pton(2,"192.168.1.2",&DAT_00491714);
      if (0 < iVar1) {
        return DAT_004898b0;
      }
      printf("inet_pton error for %s\n","192.168.1.2");
    }
  }
  return -1;
}


