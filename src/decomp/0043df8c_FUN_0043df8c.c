/* 0043df8c pro_cmd_publish_0x0102 (was FUN_0043df8c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0102(undefined4 payload) __asm__("FUN_0043df8c");
void pro_cmd_publish_0x0102(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0102,payload,0x15);
  return;
}


