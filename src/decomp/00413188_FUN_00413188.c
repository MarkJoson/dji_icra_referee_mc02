/* 00413188 game_state_kick_out_timeout_cb (was FUN_00413188) */
void game_state_kick_out_timeout_cb(void) __asm__("FUN_00413188");
void game_state_kick_out_timeout_cb(void)

{
  leave_kick_out_mode();
  GameState_ClearLightEffectBits(0x2000000);
  return;
}


