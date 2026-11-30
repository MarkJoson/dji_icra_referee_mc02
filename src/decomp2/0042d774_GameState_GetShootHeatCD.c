/* 0042d774 GameState_GetShootHeatCD */

undefined4 GameState_GetShootHeatCD(uint param_1)

{
  return (&DAT_00491dcc)[(param_1 & 0xff) + 0xc];
}


