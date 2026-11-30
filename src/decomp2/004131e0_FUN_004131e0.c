/* 004131e0 FUN_004131e0 */

void FUN_004131e0(undefined4 param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = *(uint *)(param_2 + 0xf);
  uVar2 = uVar1 << 0x18 | uVar1 >> 0x18 | uVar1 >> 8 & 0xff00 | (uVar1 & 0xff00) << 8;
  if (uVar2 == 1) {
    DAT_0048a8be = 3;
  }
  else if (uVar2 == 0) {
    RobotCfgTab_SetValid(0);
    DAT_0048ae48 = 0;
    wifi_connect_test = 1;
    gettimeofday((timeval *)&DAT_01897d08,(__timezone_ptr_t)0x0);
    DAT_0048a8be = 1;
  }
  else if (uVar2 == 2) {
    DAT_0048a8be = (undefined1)(uVar1 >> 0x18);
  }
  return;
}


