/* 00426cd4 FUN_00426cd4 */

void FUN_00426cd4(undefined4 param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  
  if (*(char *)(param_2 + 0xf) != '\x02') goto switchD_00426d24_default;
  switch(*(char *)(param_2 + 0x11) + -1) {
  case '\0':
    event_unsubscribe(&DAT_0049168c,0x1600);
    DAT_00491681 = 1;
    event_unsubscribe(&DAT_0049168c,0x20000003);
    uVar4 = 1;
    break;
  case '\x01':
    iVar3 = RobotState_GetArea();
    uVar4 = 2;
    if (iVar3 == 2) {
      iVar3 = RobotState_GetWorkMode(2);
      uVar4 = 2;
joined_r0x00426d7c:
      if (iVar3 != 1) goto switchD_00426d24_default;
    }
    break;
  case '\x02':
    iVar3 = RobotState_GetArea();
    uVar4 = 4;
    if (iVar3 == 4) {
      iVar3 = RobotState_GetWorkMode(4);
      uVar4 = 4;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x03':
    iVar3 = RobotState_GetArea();
    uVar4 = 5;
    if (iVar3 == 5) {
      iVar3 = RobotState_GetWorkMode(5);
      uVar4 = 5;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x04':
    iVar3 = RobotState_GetArea();
    uVar4 = 3;
    if (iVar3 == 3) {
      iVar3 = RobotState_GetWorkMode(3);
      uVar4 = 3;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x05':
    iVar3 = RobotState_GetArea();
    uVar4 = 6;
    if (iVar3 == 6) {
      iVar3 = RobotState_GetWorkMode(6);
      uVar4 = 6;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x06':
    if (*(char *)(param_2 + 0x12) == '\0') {
      mon_camera_force_set_channel(0xb);
      event_unsubscribe(&DAT_0049168c,0x1600);
      DAT_00491681 = 1;
      event_unsubscribe(&DAT_0049168c,0x20000003);
      uVar4 = 4;
      break;
    }
  default:
    goto switchD_00426d24_default;
  }
  prepare_work_mode(uVar4);
switchD_00426d24_default:
  if ((byte)(*(char *)(param_2 + 0xf) - 1U) < 2) {
    cVar1 = *(char *)(param_2 + 0x11);
    if ((cVar1 == -0x33) || (cVar2 = *(char *)(param_2 + 0x13), cVar2 == -0x33)) {
      iVar3 = RobotState_GetArea();
      uVar4 = 3;
      if (iVar3 != 3) goto LAB_00427030;
      iVar3 = RobotState_GetWorkMode(3);
      uVar4 = 3;
    }
    else if ((cVar1 == -0x32) || (cVar2 == -0x32)) {
      iVar3 = RobotState_GetArea();
      uVar4 = 6;
      if (iVar3 != 6) goto LAB_00427030;
      iVar3 = RobotState_GetWorkMode(6);
      uVar4 = 6;
    }
    else if ((cVar1 == -0x36) || (cVar2 == -0x36)) {
      iVar3 = RobotState_GetArea();
      uVar4 = 2;
      if (iVar3 != 2) goto LAB_00427030;
      iVar3 = RobotState_GetWorkMode(2);
      uVar4 = 2;
    }
    else {
      if ((cVar1 == -0x37) || (cVar2 == -0x37)) {
        event_unsubscribe(&DAT_0049168c,0x1600);
        DAT_00491681 = 1;
        event_unsubscribe(&DAT_0049168c,0x20000003);
        uVar4 = 1;
        goto LAB_00427030;
      }
      if ((cVar1 == -0x34) || (cVar2 == -0x34)) {
        iVar3 = RobotState_GetArea();
        uVar4 = 5;
        if (iVar3 != 5) goto LAB_00427030;
        iVar3 = RobotState_GetWorkMode(5);
        uVar4 = 5;
      }
      else {
        if ((cVar1 != -0x35) && (cVar2 != -0x35)) {
          return;
        }
        iVar3 = RobotState_GetArea();
        uVar4 = 4;
        if (iVar3 != 4) goto LAB_00427030;
        iVar3 = RobotState_GetWorkMode(4);
        uVar4 = 4;
      }
    }
    if (iVar3 == 1) {
LAB_00427030:
      prepare_work_mode(uVar4);
      return;
    }
  }
  return;
}


