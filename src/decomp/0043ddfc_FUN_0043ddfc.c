/* 0043ddfc pro_cmd_publish_0x002f (was FUN_0043ddfc) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x002f(undefined4 payload) __asm__("FUN_0043ddfc");
void pro_cmd_publish_0x002f(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x002f,payload,0x111);
  return;
}


