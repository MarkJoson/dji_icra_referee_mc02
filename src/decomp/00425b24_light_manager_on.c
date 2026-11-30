/* 00425b24 light_manager_on */

void light_manager_on(void)

{
  g_light_effect_mask = g_light_effect_mask & 0xff7fffff;
  return;
}


