/* 0043e194 pro_cmd_publish_0x0023 (was FUN_0043e194) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0023(undefined4 payload) __asm__("FUN_0043e194");
void pro_cmd_publish_0x0023(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0023,payload,0x15a);
  return;
}


