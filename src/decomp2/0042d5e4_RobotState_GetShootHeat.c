/* 0042d5e4 RobotState_GetShootHeat */

undefined4 RobotState_GetShootHeat(uint param_1)

{
  return *(undefined4 *)(&DAT_00491e14 + ((param_1 & 0xff) + 10) * 4);
}


