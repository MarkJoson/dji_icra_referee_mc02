/* 0043dd98 pro_cmd_publish_0x39a0 (was FUN_0043dd98) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x39a0(undefined4 payload) __asm__("FUN_0043dd98");
void pro_cmd_publish_0x39a0(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x39a0,payload,0x23);
  return;
}


