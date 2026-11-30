/* 0043df28 pro_cmd_publish_0x1408 (was FUN_0043df28) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1408(undefined4 payload) __asm__("FUN_0043df28");
void pro_cmd_publish_0x1408(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1408,payload,0x12);
  return;
}


