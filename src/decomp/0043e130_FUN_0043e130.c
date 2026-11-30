/* 0043e130 pro_cmd_publish_0x1204 (was FUN_0043e130) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1204(undefined4 payload) __asm__("FUN_0043e130");
void pro_cmd_publish_0x1204(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1204,payload,0x1d);
  return;
}


