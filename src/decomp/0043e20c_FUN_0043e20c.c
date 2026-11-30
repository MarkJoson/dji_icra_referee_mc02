/* 0043e20c pro_cmd_publish_0x1805 (was FUN_0043e20c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1805(undefined4 payload) __asm__("FUN_0043e20c");
void pro_cmd_publish_0x1805(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1805,payload,0x41);
  return;
}


