/* 0043df3c pro_cmd_publish_0x1407 (was FUN_0043df3c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1407(undefined4 payload) __asm__("FUN_0043df3c");
void pro_cmd_publish_0x1407(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1407,payload,0x15);
  return;
}


