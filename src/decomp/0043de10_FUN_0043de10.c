/* 0043de10 pro_cmd_publish_0x1807 (was FUN_0043de10) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1807(undefined4 payload) __asm__("FUN_0043de10");
void pro_cmd_publish_0x1807(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1807,payload,0x22);
  return;
}


