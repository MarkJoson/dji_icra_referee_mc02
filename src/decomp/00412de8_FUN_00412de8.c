/* 00412de8 game_state_attacked_42mm_timeout_cb (was FUN_00412de8) */
void game_state_attacked_42mm_timeout_cb(void) __asm__("FUN_00412de8");
void game_state_attacked_42mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x200000);
  return;
}


