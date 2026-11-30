/* 0042d710 GameState_SetShootHeatThreshold */

void GameState_SetShootHeatThreshold(uint param_1,undefined4 param_2)

{
  *(undefined4 *)(&DAT_00491dc8 + ((param_1 & 0xff) + 10) * 4) = param_2;
  return;
}


