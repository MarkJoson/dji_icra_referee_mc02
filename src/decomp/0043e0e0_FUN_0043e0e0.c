/* 0043e0e0 pro_cmd_publish_0x1801 (was FUN_0043e0e0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1801(undefined4 payload) __asm__("FUN_0043e0e0");
void pro_cmd_publish_0x1801(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1801,payload,0x93);
  return;
}


