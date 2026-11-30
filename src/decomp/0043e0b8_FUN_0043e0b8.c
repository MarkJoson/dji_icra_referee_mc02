/* 0043e0b8 pro_cmd_publish_0x00e1 (was FUN_0043e0b8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00e1(undefined4 payload) __asm__("FUN_0043e0b8");
void pro_cmd_publish_0x00e1(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00e1,payload,0x75);
  return;
}


