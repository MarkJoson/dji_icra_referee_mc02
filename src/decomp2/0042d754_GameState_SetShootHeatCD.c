/* 0042d754 GameState_SetShootHeatCD */

void GameState_SetShootHeatCD(uint param_1,undefined4 param_2)

{
  (&DAT_00491dcc)[(param_1 & 0xff) + 0xc] = param_2;
  return;
}


