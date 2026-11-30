/* 0043dfc8 pro_cmd_publish_0x0099 (was FUN_0043dfc8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0099(undefined4 payload) __asm__("FUN_0043dfc8");
void pro_cmd_publish_0x0099(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0099,payload,0x200);
  return;
}


