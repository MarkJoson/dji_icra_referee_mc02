/* 00429ec0 FUN_00429ec0 */

void FUN_00429ec0(undefined1 *param_1,char *param_2,undefined2 *param_3)

{
  undefined1 uVar1;
  int iVar2;
  
  uVar1 = param_1[1];
  sysparam_set_robotid(*param_1);
  sysparam_set_robottype(uVar1);
  camera_update_channel();
  iVar2 = sysparam_save();
  *param_3 = 1;
  *param_2 = -(iVar2 != 0);
  return;
}


