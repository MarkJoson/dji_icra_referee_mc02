/* 0043e090 pro_cmd_publish_0x00e5 (was FUN_0043e090) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00e5(undefined4 payload) __asm__("FUN_0043e090");
void pro_cmd_publish_0x00e5(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00e5,payload,0x75);
  return;
}


