/* 0042d774 GameState_GetShootHeatCD */

undefined4 GameState_GetShootHeatCD(uint robot_index)

{
  return (&g_game_state_cur_hp)[(robot_index & 0xff) + 0xc];
}


