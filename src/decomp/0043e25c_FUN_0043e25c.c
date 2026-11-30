/* 0043e25c pro_cmd_publish_0x1500 (was FUN_0043e25c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1500(undefined4 payload) __asm__("FUN_0043e25c");
void pro_cmd_publish_0x1500(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1500,payload,0x12);
  return;
}


