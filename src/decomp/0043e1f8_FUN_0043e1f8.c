/* 0043e1f8 pro_cmd_publish_0x1803 (was FUN_0043e1f8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1803(undefined4 payload) __asm__("FUN_0043e1f8");
void pro_cmd_publish_0x1803(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1803,payload,0x14);
  return;
}


