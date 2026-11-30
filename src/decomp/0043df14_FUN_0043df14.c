/* 0043df14 pro_cmd_publish_0x1409 (was FUN_0043df14) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1409(undefined4 payload) __asm__("FUN_0043df14");
void pro_cmd_publish_0x1409(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1409,payload,0x31);
  return;
}


