/* 00429238 svrsock_init */

int svrsock_init(void)

{
  int iVar1;
  char *param1;
  
  DAT_004898b4 = socket(2,1,0);
  if (DAT_004898b4 < 0) {
    return -1;
  }
  DAT_00491720 = 2;
  DAT_00491724 = 0;
  DAT_00491728 = 0;
  DAT_0049172c = 0;
  DAT_00491722 = 60000;
  iVar1 = FUN_00429140(DAT_004898b4);
  if (iVar1 < 0) {
    return -1;
  }
  iVar1 = bind(DAT_004898b4,(sockaddr *)&DAT_00491720,0x10);
  if (iVar1 < 0) {
    return -1;
  }
  DAT_00491730 = 2;
  DAT_00491734 = 0;
  DAT_00491738 = 0;
  DAT_0049173c = 0;
  DAT_00491732 = 0xf295;
  iVar1 = inet_pton(2,"192.168.1.2",&DAT_00491734);
  if (iVar1 < 1) {
    return -1;
  }
  DAT_004898b0 = socket(2,1,0);
  if (DAT_004898b0 < 0) {
    return -1;
  }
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
  if (iVar1 < 0) {
    return -1;
  }
  DAT_00491710 = 2;
  DAT_00491714 = 0;
  DAT_00491718 = 0;
  DAT_0049171c = 0;
  DAT_00491712 = 0xf30e;
  iVar1 = inet_pton(2,"192.168.1.2",&DAT_00491714);
  if (0 < iVar1) {
    DAT_004916f0 = 2;
    DAT_004916f4 = 0;
    DAT_004916f8 = 0;
    DAT_004916fc = 0;
    DAT_004916f2 = 0xf296;
    iVar1 = inet_pton(2,"192.168.1.2",&DAT_004916f4);
    if (0 < iVar1) {
      DAT_004916e0 = 2;
      DAT_004916e2 = 0xf297;
      DAT_004916e4 = 0;
      DAT_004916e8 = 0;
      DAT_004916ec = 0;
      iVar1 = inet_pton(2,"192.168.1.4",&DAT_004916e4);
      if (0 < iVar1) {
        return DAT_004898b4;
      }
      param1 = "192.168.1.4";
      goto override_prt_429420_c32105f2;
    }
  }
  param1 = "192.168.1.2";
override_prt_429420_c32105f2:
  printf("inet_pton error for %s\n",param1);
  return -1;
}


