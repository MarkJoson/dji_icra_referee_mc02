/* 0043e270 pro_cmd_publish_0x0085 (was FUN_0043e270) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x0085(undefined4 payload) __asm__("FUN_0043e270");
void pro_cmd_publish_0x0085(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x0085,payload,0x11);
  return;
}


