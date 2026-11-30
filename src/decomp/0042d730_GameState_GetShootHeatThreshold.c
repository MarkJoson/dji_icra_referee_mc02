/* 0042d730 GameState_GetShootHeatThreshold */

undefined4 GameState_GetShootHeatThreshold(uint robot_index)

{
  return *(undefined4 *)(&g_game_state_level + ((robot_index & 0xff) + 10) * 4);
}


