/* 0043df50 pro_cmd_publish_0x1406 (was FUN_0043df50) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1406(undefined4 payload) __asm__("FUN_0043df50");
void pro_cmd_publish_0x1406(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1406,payload,0x15);
  return;
}


