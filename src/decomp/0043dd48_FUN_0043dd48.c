/* 0043dd48 pro_cmd_publish_0x1418 (was FUN_0043dd48) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1418(undefined4 payload) __asm__("FUN_0043dd48");
void pro_cmd_publish_0x1418(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1418,payload,0xa1);
  return;
}


