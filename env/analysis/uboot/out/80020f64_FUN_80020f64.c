/* 80020f64 FUN_80020f64 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_80020f64(undefined4 param_1,uint *param_2,int *param_3,byte *param_4)

{
  byte *pbVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  byte abStack_38 [9];
  byte local_2f;
  byte local_2e;
  uint local_2c;
  
  FUN_80020b6c();
  _DAT_bf000000 = 1;
  FUN_80020b04(0x5a000000,0x20,0);
  FUN_80020b04(0,0x28,0);
  local_2c = _DAT_bf000018;
  iVar4 = 0;
  if ((((_DAT_bf000018 >> 0x10) << 0x18 | (_DAT_bf000018 >> 0x18) << 0x10) >> 0x10) +
      ((_DAT_bf000018 & 0xff) << 8 | _DAT_bf000018 >> 8 & 0xff) * 0x10000 == 0x50444653) {
    do {
      FUN_80020b04(0,0x20,0);
      local_2c = _DAT_bf000018;
      FUN_80022634(abStack_38 + iVar4,&local_2c,4);
      iVar4 = iVar4 + 4;
    } while (iVar4 != 0xc);
    if (((abStack_38[1] == 1) && (abStack_38[6] == '\x01')) && (8 < abStack_38[7])) {
      uVar5 = (uint)local_2e << 0x10 | (uint)local_2f << 8 | (uint)abStack_38[8];
      FUN_80020b04(0,0,1);
      local_2c = FUN_80020c58(uVar5,2);
      if ((int)local_2c < 1) {
        return 1;
      }
      if (param_2 != (uint *)0x0) {
        *param_2 = local_2c + 1 >> 3;
      }
      local_2c = FUN_80020c58(uVar5,8);
      FUN_80022634(abStack_38,&local_2c,4);
      local_2c = FUN_80020c58(uVar5,9);
      FUN_80022634(abStack_38 + 4,&local_2c,4);
      pbVar1 = abStack_38 + 1;
      bVar3 = 0;
      uVar5 = 0;
      while( true ) {
        uVar2 = (uint)abStack_38[1];
        if ((uVar2 != 0) && (uVar5 < uVar2)) {
          bVar3 = pbVar1[-1];
          uVar5 = uVar2;
        }
        pbVar1 = pbVar1 + 2;
        if (pbVar1 == &local_2f) break;
        abStack_38[1] = *pbVar1;
      }
      if (uVar5 == 0) {
        return 1;
      }
      if (param_3 != (int *)0x0) {
        *param_3 = 1 << (uVar5 & 0x1f);
      }
      if (param_4 != (byte *)0x0) {
        *param_4 = bVar3;
      }
      FUN_80020af0();
      return 0;
    }
  }
  FUN_80020b04(0,0,1);
  FUN_80020af0();
  return 1;
}


