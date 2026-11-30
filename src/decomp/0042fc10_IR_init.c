/* 0042fc10 IR_init */

void IR_init(void)

{
  event_publisher_init(&g_ir_event_publisher,0x20000003,4);
  lib_ir_init();
  return;
}


