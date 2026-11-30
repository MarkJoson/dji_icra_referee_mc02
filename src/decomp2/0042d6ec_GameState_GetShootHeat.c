/* 0042d6ec GameState_GetShootHeat */

undefined4 GameState_GetShootHeat(uint param_1)

{
  return (&DAT_00491dcc)[(param_1 & 0xff) + 6];
}


