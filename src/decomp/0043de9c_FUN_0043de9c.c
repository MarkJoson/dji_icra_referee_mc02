/* 0043de9c pro_cmd_publish_0x140e (was FUN_0043de9c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140e(undefined4 payload) __asm__("FUN_0043de9c");
void pro_cmd_publish_0x140e(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140e,payload,0x21);
  return;
}


