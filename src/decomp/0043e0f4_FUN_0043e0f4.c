/* 0043e0f4 pro_cmd_publish_0x1800 (was FUN_0043e0f4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1800(undefined4 payload) __asm__("FUN_0043e0f4");
void pro_cmd_publish_0x1800(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1800,payload,0x93);
  return;
}


