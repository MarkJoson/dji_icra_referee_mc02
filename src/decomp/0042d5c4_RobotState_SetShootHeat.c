/* 0042d5c4 RobotState_SetShootHeat */

void RobotState_SetShootHeat(uint param_1,undefined4 param_2)

{
  *(undefined4 *)(&DAT_00491e14 + ((param_1 & 0xff) + 10) * 4) = param_2;
  return;
}


