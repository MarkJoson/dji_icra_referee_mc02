/* 0043e11c pro_cmd_publish_0x0028 (was FUN_0043e11c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0028(undefined4 payload) __asm__("FUN_0043e11c");
void pro_cmd_publish_0x0028(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0028,payload,0x93);
  return;
}


