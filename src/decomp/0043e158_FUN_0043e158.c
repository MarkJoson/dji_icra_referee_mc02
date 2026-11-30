/* 0043e158 pro_cmd_publish_0x0024 (was FUN_0043e158) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0024(undefined4 payload) __asm__("FUN_0043e158");
void pro_cmd_publish_0x0024(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0024,payload,0x55);
  return;
}


