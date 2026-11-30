/* 0042d6cc GameState_SetShootHeat */

void GameState_SetShootHeat(uint robot_index,undefined4 shoot_heat)

{
  (&g_game_state_cur_hp)[(robot_index & 0xff) + 6] = shoot_heat;
  return;
}


