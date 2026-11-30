/* 0042d5e4 RobotState_GetShootHeat */

undefined4 RobotState_GetShootHeat(uint robot_index)

{
  return *(undefined4 *)(&g_robot_state_shoot_heat_tab + ((robot_index & 0xff) + 10) * 4);
}


