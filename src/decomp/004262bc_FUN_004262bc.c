/* 004262bc module_mon_get_robot_type_cb (was FUN_004262bc) */
void module_mon_get_robot_type_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_004262bc");
void module_mon_get_robot_type_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: robot_id_be/module_type_be/robot_color form the cmd 0x2002 robot type reply. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int robot_type;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[8210];
#define robot_id_be (*( undefined4 * )( __frame + 0 ))
#define module_type_be (*( undefined4 * )( __frame + 4 ))
#define robot_color (*( byte * )( __frame + 8 ))

  robot_type = sysparam_get_robottype();
  if (robot_type == 0x80) {
    robot_color = *(byte *)(event_msg + 0x17) & 3;
    module_type_be = *(undefined4 *)(event_msg + 0x13);
    robot_id_be = *(undefined4 *)(event_msg + 0xf);
    protocol_sendcfg_receiver(sendcfg_ctx,0x93,0,0);
    protocol_send_v0(sendcfg_ctx,0x2002,&robot_id_be,9);
  }
  return;
}


