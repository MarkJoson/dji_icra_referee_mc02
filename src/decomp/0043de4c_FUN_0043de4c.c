/* 0043de4c pro_cmd_publish_0x1414 (was FUN_0043de4c) */
/* Renamed: param_1 -> payload */
void pro_cmd_publish_0x1414(undefined4 payload) __asm__("FUN_0043de4c");
void pro_cmd_publish_0x1414(undefined4 payload)

{
  event_publish(&g_pro_cmd_publisher_0x1414,payload,0x3d);
  return;
}


