/* 0043e02c pro_cmd_publish_0x00ef (was FUN_0043e02c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00ef(undefined4 payload) __asm__("FUN_0043e02c");
void pro_cmd_publish_0x00ef(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00ef,payload,0x75);
  return;
}


