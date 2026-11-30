/* 0043de38 pro_cmd_publish_0x1416 (was FUN_0043de38) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1416(undefined4 payload) __asm__("FUN_0043de38");
void pro_cmd_publish_0x1416(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1416,payload,0x92);
  return;
}


