/* 0042d710 GameState_SetShootHeatThreshold */

void GameState_SetShootHeatThreshold(uint robot_index,undefined4 threshold)

{
  *(undefined4 *)(&g_game_state_level + ((robot_index & 0xff) + 10) * 4) = threshold;
  return;
}


