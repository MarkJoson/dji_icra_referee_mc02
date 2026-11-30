/* 0043dd84 pro_cmd_publish_0x1a07 (was FUN_0043dd84) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1a07(undefined4 payload) __asm__("FUN_0043dd84");
void pro_cmd_publish_0x1a07(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1a07,payload,0x2d);
  return;
}


