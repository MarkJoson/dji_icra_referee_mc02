/* 0043de88 pro_cmd_publish_0x1410 (was FUN_0043de88) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1410(undefined4 payload) __asm__("FUN_0043de88");
void pro_cmd_publish_0x1410(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1410,payload,0x12);
  return;
}


