/* 0043e180 pro_cmd_publish_0x0002 (was FUN_0043e180) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0002(undefined4 payload) __asm__("FUN_0043e180");
void pro_cmd_publish_0x0002(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0002,payload,0x15);
  return;
}


