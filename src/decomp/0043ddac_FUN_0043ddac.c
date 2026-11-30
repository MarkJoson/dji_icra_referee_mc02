/* 0043ddac pro_cmd_publish_0x0032 (was FUN_0043ddac) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0032(undefined4 payload) __asm__("FUN_0043ddac");
void pro_cmd_publish_0x0032(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0032,payload,0x12);
  return;
}


