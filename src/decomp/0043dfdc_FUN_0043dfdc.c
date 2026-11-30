/* 0043dfdc pro_cmd_publish_0x0092 (was FUN_0043dfdc) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0092(undefined4 payload) __asm__("FUN_0043dfdc");
void pro_cmd_publish_0x0092(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0092,payload,0x200);
  return;
}


