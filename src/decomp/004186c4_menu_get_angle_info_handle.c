/* 004186c4 menu_get_angle_info_handle */

void menu_get_angle_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: gimbal angle packet */

{
  int online_rc; /* module online check result */
  
  online_rc = RobotState_ModuleIsOnLine(0xc);
  if (online_rc == 0) {
    online_rc = RobotState_ModuleIsOnLine(0xb);
    if (online_rc == 0) {
      return;
    }
    if ((*(byte *)(packet + 9) & 0x1f) != 0) {
      return;
    }
  }
  else if ((*(byte *)(packet + 9) & 0x1f) != 1) {
    return;
  }
  g_ui_gimbal_angle = HOST_ENDIAN_FLOAT(*(undefined4 *)(packet + 0xf));
  return;
}


