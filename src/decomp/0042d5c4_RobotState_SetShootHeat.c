/* 0042d5c4 RobotState_SetShootHeat */

void RobotState_SetShootHeat(uint robot_index,undefined4 shoot_heat)

{
  *(undefined4 *)(&g_robot_state_shoot_heat_tab + ((robot_index & 0xff) + 10) * 4) = shoot_heat;
  return;
}


