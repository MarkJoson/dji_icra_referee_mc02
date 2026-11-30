/* 0043deb0 pro_cmd_publish_0x140f (was FUN_0043deb0) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140f(undefined4 payload) __asm__("FUN_0043deb0");
void pro_cmd_publish_0x140f(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140f,payload,0x12);
  return;
}


