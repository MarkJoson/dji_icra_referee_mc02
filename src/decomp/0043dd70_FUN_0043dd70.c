/* 0043dd70 pro_cmd_publish_0x1a08 (was FUN_0043dd70) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1a08(undefined4 payload) __asm__("FUN_0043dd70");
void pro_cmd_publish_0x1a08(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1a08,payload,0x31);
  return;
}


