/* 0043df64 pro_cmd_publish_0x1404 (was FUN_0043df64) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1404(undefined4 payload) __asm__("FUN_0043df64");
void pro_cmd_publish_0x1404(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1404,payload,0x17);
  return;
}


