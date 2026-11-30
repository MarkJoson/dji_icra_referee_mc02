/* 0043e1e4 pro_cmd_publish_0x1301 (was FUN_0043e1e4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1301(undefined4 payload) __asm__("FUN_0043e1e4");
void pro_cmd_publish_0x1301(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1301,payload,0x14);
  return;
}


