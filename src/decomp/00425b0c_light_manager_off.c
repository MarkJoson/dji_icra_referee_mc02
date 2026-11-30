/* 00425b0c light_manager_off */

void light_manager_off(void)

{
  g_light_effect_mask = g_light_effect_mask | 0x800000;
  return;
}


