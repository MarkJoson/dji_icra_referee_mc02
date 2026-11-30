/* 0043dd5c pro_cmd_publish_0x0037 (was FUN_0043dd5c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0037(undefined4 payload) __asm__("FUN_0043dd5c");
void pro_cmd_publish_0x0037(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0037,payload,0x15);
  return;
}


