/* 0042d6ec GameState_GetShootHeat */

undefined4 GameState_GetShootHeat(uint robot_index)

{
  return (&g_game_state_cur_hp)[(robot_index & 0xff) + 6];
}


