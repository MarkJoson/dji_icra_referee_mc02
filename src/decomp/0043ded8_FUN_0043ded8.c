/* 0043ded8 pro_cmd_publish_0x140c (was FUN_0043ded8) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x140c(undefined4 payload) __asm__("FUN_0043ded8");
void pro_cmd_publish_0x140c(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x140c,payload,0x12);
  return;
}


