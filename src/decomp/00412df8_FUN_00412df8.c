/* 00412df8 game_state_find_robot_timeout_cb (was FUN_00412df8) */
void game_state_find_robot_timeout_cb(void) __asm__("FUN_00412df8");
void game_state_find_robot_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x400000);
  return;
}


