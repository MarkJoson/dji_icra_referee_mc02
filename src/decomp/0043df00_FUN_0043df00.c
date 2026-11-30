/* 0043df00 pro_cmd_publish_0x140a (was FUN_0043df00) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140a(undefined4 payload) __asm__("FUN_0043df00");
void pro_cmd_publish_0x140a(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140a,payload,0x12);
  return;
}


