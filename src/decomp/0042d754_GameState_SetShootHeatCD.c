/* 0042d754 GameState_SetShootHeatCD */

void GameState_SetShootHeatCD(uint robot_index,undefined4 cooldown)

{
  (&g_game_state_cur_hp)[(robot_index & 0xff) + 0xc] = cooldown;
  return;
}


