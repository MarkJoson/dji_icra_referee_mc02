/* 0043e1a8 pro_cmd_publish_0x0021 (was FUN_0043e1a8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0021(undefined4 payload) __asm__("FUN_0043e1a8");
void pro_cmd_publish_0x0021(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0021,payload,0x15);
  return;
}


