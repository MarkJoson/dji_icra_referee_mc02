/* 0043e108 pro_cmd_publish_0x002a (was FUN_0043e108) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x002a(undefined4 payload) __asm__("FUN_0043e108");
void pro_cmd_publish_0x002a(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x002a,payload,0x93);
  return;
}


