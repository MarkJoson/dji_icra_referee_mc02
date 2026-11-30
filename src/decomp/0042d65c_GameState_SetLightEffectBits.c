/* 0042d65c GameState_SetLightEffectBits */

void GameState_SetLightEffectBits(uint effect_bits)

{
  g_game_state_light_effect = effect_bits | g_game_state_light_effect;
  return;
}


