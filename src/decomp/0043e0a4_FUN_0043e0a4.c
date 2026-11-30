/* 0043e0a4 pro_cmd_publish_0x00e3 (was FUN_0043e0a4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00e3(undefined4 payload) __asm__("FUN_0043e0a4");
void pro_cmd_publish_0x00e3(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00e3,payload,0x75);
  return;
}


