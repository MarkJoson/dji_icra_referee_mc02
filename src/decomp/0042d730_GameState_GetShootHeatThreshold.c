/* 0042d730 GameState_GetShootHeatThreshold */

undefined4 GameState_GetShootHeatThreshold(uint param_1)

{
  return *(undefined4 *)(&DAT_00491dc8 + ((param_1 & 0xff) + 10) * 4);
}


