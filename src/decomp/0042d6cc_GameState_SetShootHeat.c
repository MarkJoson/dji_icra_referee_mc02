/* 0042d6cc GameState_SetShootHeat */

void GameState_SetShootHeat(uint param_1,undefined4 param_2)

{
  (&DAT_00491dcc)[(param_1 & 0xff) + 6] = param_2;
  return;
}


