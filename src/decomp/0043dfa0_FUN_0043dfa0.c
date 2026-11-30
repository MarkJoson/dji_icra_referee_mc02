/* 0043dfa0 pro_cmd_publish_0x0101 (was FUN_0043dfa0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0101(undefined4 payload) __asm__("FUN_0043dfa0");
void pro_cmd_publish_0x0101(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0101,payload,0x1f);
  return;
}


