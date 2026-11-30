/* 0043dde8 pro_cmd_publish_0x1018 (was FUN_0043dde8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1018(undefined4 payload) __asm__("FUN_0043dde8");
void pro_cmd_publish_0x1018(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1018,payload,0x1d);
  return;
}


