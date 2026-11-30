/* 0043e144 pro_cmd_publish_0x1203 (was FUN_0043e144) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1203(undefined4 payload) __asm__("FUN_0043e144");
void pro_cmd_publish_0x1203(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1203,payload,0x12);
  return;
}


