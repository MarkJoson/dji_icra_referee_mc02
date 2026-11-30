/* 0043ddc0 pro_cmd_publish_0x0031 (was FUN_0043ddc0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0031(undefined4 payload) __asm__("FUN_0043ddc0");
void pro_cmd_publish_0x0031(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0031,payload,0x26);
  return;
}


