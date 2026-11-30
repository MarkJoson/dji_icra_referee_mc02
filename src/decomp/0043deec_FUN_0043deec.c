/* 0043deec pro_cmd_publish_0x140b (was FUN_0043deec) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140b(undefined4 payload) __asm__("FUN_0043deec");
void pro_cmd_publish_0x140b(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140b,payload,0x112);
  return;
}


