/* 0043e1d0 pro_cmd_publish_0x1305 (was FUN_0043e1d0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1305(undefined4 payload) __asm__("FUN_0043e1d0");
void pro_cmd_publish_0x1305(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1305,payload,0x12);
  return;
}


