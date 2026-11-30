/* 00427b7c ir_cmd_cb (was FUN_00427b7c) */
void ir_cmd_cb(undefined4 unused_ctx,undefined4 *ir_event) __asm__("FUN_00427b7c");
void ir_cmd_cb(undefined4 unused_ctx,undefined4 *ir_event)

{
  /* wave 2: ir_event->key code selects the action; target_work_mode feeds prepare_work_mode. */
  int area_or_mode;
  undefined4 target_work_mode;
  
  light_manager_ir_recv_handler();
  switch(*ir_event) {
  case 1:
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    target_work_mode = 1;
    goto LAB_00427c0c;
  case 2:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 2;
    if (area_or_mode != 2) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(2);
    target_work_mode = 2;
    break;
  case 3:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 3;
    if (area_or_mode != 3) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(3);
    target_work_mode = 3;
    break;
  case 4:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 4;
    if (area_or_mode != 4) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(4);
    target_work_mode = 4;
    break;
  case 5:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 5;
    if (area_or_mode != 5) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(5);
    target_work_mode = 5;
    break;
  case 6:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 7;
    if (area_or_mode != 7) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(7);
    target_work_mode = 7;
    break;
  case 7:
    enter_offline_mode();
    return;
  case 8:
    target_work_mode = 0;
    goto LAB_00427d4c;
  case 9:
    target_work_mode = GameState_GetMaxHP();
LAB_00427d4c:
    GameState_SetCurHP(target_work_mode);
    return;
  case 10:
    area_or_mode = RobotState_GetArea();
    target_work_mode = 6;
    if (area_or_mode != 6) goto LAB_00427c0c;
    area_or_mode = RobotState_GetWorkMode(6);
    target_work_mode = 6;
    break;
  case 0xb:
    developer_option_cmd(1);
    return;
  default:
    goto switchD_00427bbc_default;
  }
  if (area_or_mode != 1) {
switchD_00427bbc_default:
    return;
  }
LAB_00427c0c:
  prepare_work_mode(target_work_mode);
  return;
}


