/* 80020c58 FUN_80020c58 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_80020c58(int param_1,int param_2)

{
  FUN_80020b04(param_2 * 4 + -4 + param_1 | 0x5a000000,0x20,0);
  FUN_80020b04(0,0x28,1);
  return (((_DAT_bf000018 >> 0x10) << 0x18 | (_DAT_bf000018 >> 0x18) << 0x10) >> 0x10) +
         ((_DAT_bf000018 & 0xff) << 8 | _DAT_bf000018 >> 8 & 0xff) * 0x10000;
}


