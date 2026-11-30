/* 0042c744 RobotCfgTab_Load */

void RobotCfgTab_Load(undefined1 param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_0042c440(param_1);
  iVar2 = param_read(0,uVar1,workCfgTab);
  if ((iVar2 != 0x145) || (iVar2 = verify_crc16(workCfgTab,0x145), iVar2 == 0)) {
    FUN_0042c5c0(param_1);
    puts("@@ kamin RobotCfgTab_LoadDefault.\r");
  }
  FUN_0042c4dc();
  return;
}


