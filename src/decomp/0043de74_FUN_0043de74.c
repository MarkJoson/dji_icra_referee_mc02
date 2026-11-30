/* 0043de74 pro_cmd_publish_0x1412 (was FUN_0043de74) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1412(undefined4 payload) __asm__("FUN_0043de74");
void pro_cmd_publish_0x1412(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1412,payload,0x27);
  return;
}


