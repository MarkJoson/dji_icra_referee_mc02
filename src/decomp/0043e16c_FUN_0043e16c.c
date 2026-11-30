/* 0043e16c pro_cmd_publish_0x1200 (was FUN_0043e16c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1200(undefined4 payload) __asm__("FUN_0043e16c");
void pro_cmd_publish_0x1200(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1200,payload,0x26);
  return;
}


