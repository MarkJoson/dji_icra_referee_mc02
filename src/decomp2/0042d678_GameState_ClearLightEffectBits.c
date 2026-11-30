/* 0042d678 GameState_ClearLightEffectBits */

void GameState_ClearLightEffectBits(uint param_1)

{
  DAT_00491ddc = ~param_1 & DAT_00491ddc;
  return;
}


