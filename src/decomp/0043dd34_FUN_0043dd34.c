/* 0043dd34 pro_cmd_publish_0xffff (was FUN_0043dd34) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0xffff(undefined4 payload) __asm__("FUN_0043dd34");
void pro_cmd_publish_0xffff(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0xffff,payload,0x12);
  return;
}


