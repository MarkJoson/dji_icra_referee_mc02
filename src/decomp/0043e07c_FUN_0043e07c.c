/* 0043e07c pro_cmd_publish_0x00e7 (was FUN_0043e07c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00e7(undefined4 payload) __asm__("FUN_0043e07c");
void pro_cmd_publish_0x00e7(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00e7,payload,0x75);
  return;
}


