/* 0043e054 pro_cmd_publish_0x00eb (was FUN_0043e054) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00eb(undefined4 payload) __asm__("FUN_0043e054");
void pro_cmd_publish_0x00eb(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00eb,payload,0x75);
  return;
}


