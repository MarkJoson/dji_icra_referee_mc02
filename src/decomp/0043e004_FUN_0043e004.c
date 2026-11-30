/* 0043e004 pro_cmd_publish_0x1502 (was FUN_0043e004) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1502(undefined4 payload) __asm__("FUN_0043e004");
void pro_cmd_publish_0x1502(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1502,payload,0x12);
  return;
}


