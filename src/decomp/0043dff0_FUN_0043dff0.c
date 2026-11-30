/* 0043dff0 pro_cmd_publish_0x0091 (was FUN_0043dff0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0091(undefined4 payload) __asm__("FUN_0043dff0");
void pro_cmd_publish_0x0091(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0091,payload,0x200);
  return;
}


