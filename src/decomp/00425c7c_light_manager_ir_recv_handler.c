/* 00425c7c light_manager_ir_recv_handler */

void light_manager_ir_recv_handler(void)

{
  g_light_effect_mask = g_light_effect_mask | 0x1000000;
  return;
}


