/* 0042d678 GameState_ClearLightEffectBits */

void GameState_ClearLightEffectBits(uint effect_bits)

{
  g_game_state_light_effect = ~effect_bits & g_game_state_light_effect;
  return;
}


