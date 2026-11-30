/* 00426cd4 mon_game_status_cb (was FUN_00426cd4) */
void mon_game_status_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426cd4");
void mon_game_status_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: target_work_mode is passed to prepare_work_mode after the status mapping. */
  char game_status_a;
  char game_status_b;
  int area_or_mode;
  undefined4 target_work_mode;
  
  if (*(char *)(event_msg + 0xf) != '\x02') goto switchD_00426d24_default;
  switch(*(char *)(event_msg + 0x11) + -1) {
  case '\0':
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    target_work_mode = 1;
    break;
  case '\x01':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 2;
    if (area_or_mode == 2) {
      area_or_mode = RobotState_GetWorkMode(2);
      target_work_mode = 2;
joined_r0x00426d7c:
      if (area_or_mode != 1) goto switchD_00426d24_default;
    }
    break;
  case '\x02':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 4;
    if (area_or_mode == 4) {
      area_or_mode = RobotState_GetWorkMode(4);
      target_work_mode = 4;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x03':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 5;
    if (area_or_mode == 5) {
      area_or_mode = RobotState_GetWorkMode(5);
      target_work_mode = 5;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x04':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 3;
    if (area_or_mode == 3) {
      area_or_mode = RobotState_GetWorkMode(3);
      target_work_mode = 3;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x05':
    area_or_mode = RobotState_GetArea();
    target_work_mode = 6;
    if (area_or_mode == 6) {
      area_or_mode = RobotState_GetWorkMode(6);
      target_work_mode = 6;
      goto joined_r0x00426d7c;
    }
    break;
  case '\x06':
    if (*(char *)(event_msg + 0x12) == '\0') {
      mon_camera_force_set_channel(0xb);
      event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
      g_kick_out_mode_active = 1;
      event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
      target_work_mode = 4;
      break;
    }
  default:
    goto switchD_00426d24_default;
  }
  prepare_work_mode(target_work_mode);
switchD_00426d24_default:
  if ((byte)(*(char *)(event_msg + 0xf) - 1U) < 2) {
    game_status_a = *(char *)(event_msg + 0x11);
    if ((game_status_a == -0x33) || (game_status_b = *(char *)(event_msg + 0x13), game_status_b == -0x33)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 3;
      if (area_or_mode != 3) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(3);
      target_work_mode = 3;
    }
    else if ((game_status_a == -0x32) || (game_status_b == -0x32)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 6;
      if (area_or_mode != 6) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(6);
      target_work_mode = 6;
    }
    else if ((game_status_a == -0x36) || (game_status_b == -0x36)) {
      area_or_mode = RobotState_GetArea();
      target_work_mode = 2;
      if (area_or_mode != 2) goto LAB_00427030;
      area_or_mode = RobotState_GetWorkMode(2);
      target_work_mode = 2;
    }
    else {
      if ((game_status_a == -0x37) || (game_status_b == -0x37)) {
        event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
        g_kick_out_mode_active = 1;
        event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
        target_work_mode = 1;
        goto LAB_00427030;
      }
      if ((game_status_a == -0x34) || (game_status_b == -0x34)) {
        area_or_mode = RobotState_GetArea();
        target_work_mode = 5;
        if (area_or_mode != 5) goto LAB_00427030;
        area_or_mode = RobotState_GetWorkMode(5);
        target_work_mode = 5;
      }
      else {
        if ((game_status_a != -0x35) && (game_status_b != -0x35)) {
          return;
        }
        area_or_mode = RobotState_GetArea();
        target_work_mode = 4;
        if (area_or_mode != 4) goto LAB_00427030;
        area_or_mode = RobotState_GetWorkMode(4);
        target_work_mode = 4;
      }
    }
    if (area_or_mode == 1) {
LAB_00427030:
      prepare_work_mode(target_work_mode);
      return;
    }
  }
  return;
}


