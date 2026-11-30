/* 0043e220 pro_cmd_publish_0x1600 (was FUN_0043e220) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1600(undefined4 payload) __asm__("FUN_0043e220");
void pro_cmd_publish_0x1600(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1600,payload,0x19);
  return;
}


