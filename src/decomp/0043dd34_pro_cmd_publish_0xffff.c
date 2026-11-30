/* 0043dd34 pro_cmd_publish_0xffff (was FUN_0043dd34) */
void pro_cmd_publish_0xffff(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0xffff,param_1,0x12);
  return;
}


