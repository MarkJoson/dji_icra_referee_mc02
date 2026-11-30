/* 004186c4 menu_get_angle_info_handle */

void menu_get_angle_info_handle(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = RobotState_ModuleIsOnLine(0xc);
  if (iVar1 == 0) {
    iVar1 = RobotState_ModuleIsOnLine(0xb);
    if (iVar1 == 0) {
      return;
    }
    if ((*(byte *)(param_2 + 9) & 0x1f) != 0) {
      return;
    }
  }
  else if ((*(byte *)(param_2 + 9) & 0x1f) != 1) {
    return;
  }
  DAT_0048b2fc = HOST_ENDIAN_FLOAT(*(undefined4 *)(param_2 + 0xf));
  return;
}


