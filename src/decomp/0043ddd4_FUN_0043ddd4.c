/* 0043ddd4 pro_cmd_publish_0x1019 (was FUN_0043ddd4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1019(undefined4 payload) __asm__("FUN_0043ddd4");
void pro_cmd_publish_0x1019(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1019,payload,0x12);
  return;
}


