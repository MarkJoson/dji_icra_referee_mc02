/* 0043e040 pro_cmd_publish_0x00ed (was FUN_0043e040) */
void pro_cmd_publish_0x00ed(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00ed,param_1,0x75);
  return;
}


