/* 0043dec4 pro_cmd_publish_0x140d (was FUN_0043dec4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140d(undefined4 payload) __asm__("FUN_0043dec4");
void pro_cmd_publish_0x140d(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140d,payload,0x12);
  return;
}


