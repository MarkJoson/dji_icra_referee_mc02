/* 00425b88 light_manager_bullet_test_is_off */

uint light_manager_bullet_test_is_off(void)

{
  return (g_light_effect_mask >> 0x19 ^ 1) & 1;
}


