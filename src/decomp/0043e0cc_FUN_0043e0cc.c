/* 0043e0cc pro_cmd_publish_0x0038 (was FUN_0043e0cc) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0038(undefined4 payload) __asm__("FUN_0043e0cc");
void pro_cmd_publish_0x0038(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0038,payload,0x13);
  return;
}


