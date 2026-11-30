/* 0043dd20 pro_cmd_publish_0x1419 (was FUN_0043dd20) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1419(undefined4 payload) __asm__("FUN_0043dd20");
void pro_cmd_publish_0x1419(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1419,payload,0x50);
  return;
}


