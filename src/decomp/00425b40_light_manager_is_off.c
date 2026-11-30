/* 00425b40 light_manager_is_off */

uint light_manager_is_off(void)

{
  return g_light_effect_mask & 0x800000;
}


