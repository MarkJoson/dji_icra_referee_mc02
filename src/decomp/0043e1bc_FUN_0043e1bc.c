/* 0043e1bc pro_cmd_publish_0x1303 (was FUN_0043e1bc) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1303(undefined4 payload) __asm__("FUN_0043e1bc");
void pro_cmd_publish_0x1303(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1303,payload,0x12);
  return;
}


