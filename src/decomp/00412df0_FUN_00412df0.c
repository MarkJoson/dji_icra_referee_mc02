/* 00412df0 game_state_attacked_17mm_timeout_cb (was FUN_00412df0) */
void game_state_attacked_17mm_timeout_cb(void) __asm__("FUN_00412df0");
void game_state_attacked_17mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x100000);
  return;
}


