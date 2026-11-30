/* 0043e284 pro_cmd_publish_0x0080 (was FUN_0043e284) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0080(undefined4 payload) __asm__("FUN_0043e284");
void pro_cmd_publish_0x0080(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0080,payload,0x29);
  return;
}


