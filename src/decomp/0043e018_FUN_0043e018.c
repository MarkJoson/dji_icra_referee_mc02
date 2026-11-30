/* 0043e018 pro_cmd_publish_0x0030 (was FUN_0043e018) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0030(undefined4 payload) __asm__("FUN_0043e018");
void pro_cmd_publish_0x0030(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0030,payload,0x12);
  return;
}


