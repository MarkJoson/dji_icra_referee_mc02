/* 0042d56c RobotState_SetWorkMode */

void RobotState_SetWorkMode(int work_mode)

{
  if ((work_mode == 1) && (g_robot_state_work_mode == '\x02')) {
    g_robot_state_work_mode = 3;
    return;
  }
  g_robot_state_work_mode = (char)work_mode;
  return;
}


