/* 004134e8 FUN_004134e8 */

void FUN_004134e8(undefined4 param_1,int param_2)

{
  int iVar1;
  
  RobotCfgTab_SetValid(1);
  iVar1 = RobotCfgTab_Update(param_2 + 0xf);
  if (iVar1 == 0) {
    FUN_0041328c(param_2);
    return;
  }
  return;
}


