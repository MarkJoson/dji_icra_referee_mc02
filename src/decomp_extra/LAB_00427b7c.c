/* LAB_00427b7c */

void ir_cmd_cb(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  light_manager_ir_recv_handler();
  switch(*param_2) {
  case 1:
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    uVar2 = 1;
    goto LAB_00427c0c;
  case 2:
    iVar1 = RobotState_GetArea();
    uVar2 = 2;
    if (iVar1 != 2) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(2);
    uVar2 = 2;
    break;
  case 3:
    iVar1 = RobotState_GetArea();
    uVar2 = 3;
    if (iVar1 != 3) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(3);
    uVar2 = 3;
    break;
  case 4:
    iVar1 = RobotState_GetArea();
    uVar2 = 4;
    if (iVar1 != 4) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(4);
    uVar2 = 4;
    break;
  case 5:
    iVar1 = RobotState_GetArea();
    uVar2 = 5;
    if (iVar1 != 5) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(5);
    uVar2 = 5;
    break;
  case 6:
    iVar1 = RobotState_GetArea();
    uVar2 = 7;
    if (iVar1 != 7) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(7);
    uVar2 = 7;
    break;
  case 7:
    enter_offline_mode();
    return;
  case 8:
    uVar2 = 0;
    goto LAB_00427d4c;
  case 9:
    uVar2 = GameState_GetMaxHP();
LAB_00427d4c:
    GameState_SetCurHP(uVar2);
    return;
  case 10:
    iVar1 = RobotState_GetArea();
    uVar2 = 6;
    if (iVar1 != 6) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(6);
    uVar2 = 6;
    break;
  case 0xb:
    developer_option_cmd(1);
    return;
  default:
    goto switchD_00427bbc_default;
  }
  if (iVar1 != 1) {
switchD_00427bbc_default:
    return;
  }
LAB_00427c0c:
  prepare_work_mode(uVar2);
  return;
}


