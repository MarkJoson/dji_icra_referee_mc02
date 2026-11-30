/* 0043e068 pro_cmd_publish_0x00e9 (was FUN_0043e068) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x00e9(undefined4 payload) __asm__("FUN_0043e068");
void pro_cmd_publish_0x00e9(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x00e9,payload,0x75);
  return;
}


