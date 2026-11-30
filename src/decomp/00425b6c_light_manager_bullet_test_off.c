/* 00425b6c light_manager_bullet_test_off */

void light_manager_bullet_test_off(void)

{
  g_light_effect_mask = g_light_effect_mask & 0xfdffffff;
  return;
}


