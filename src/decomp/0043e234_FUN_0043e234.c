/* 0043e234 pro_cmd_publish_0x1000 (was FUN_0043e234) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1000(undefined4 payload) __asm__("FUN_0043e234");
void pro_cmd_publish_0x1000(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1000,payload,0x1a);
  return;
}


