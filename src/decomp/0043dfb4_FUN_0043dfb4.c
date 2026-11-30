/* 0043dfb4 pro_cmd_publish_0x0100 (was FUN_0043dfb4) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0100(undefined4 payload) __asm__("FUN_0043dfb4");
void pro_cmd_publish_0x0100(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0100,payload,0x200);
  return;
}


