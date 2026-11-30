/* 0043de60 pro_cmd_publish_0x1413 (was FUN_0043de60) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1413(undefined4 payload) __asm__("FUN_0043de60");
void pro_cmd_publish_0x1413(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1413,payload,0x15);
  return;
}


