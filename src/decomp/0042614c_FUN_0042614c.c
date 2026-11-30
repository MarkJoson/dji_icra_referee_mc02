/* 0042614c module_mon_send_robot_info (was FUN_0042614c) */
void module_mon_send_robot_info(undefined4 recv_id,undefined4 recv_version,undefined4 recv_attr) __asm__("FUN_0042614c");
void module_mon_send_robot_info(undefined4 recv_id,undefined4 recv_version,undefined4 recv_attr)

{
  /* wave 2: recv_* are the protocol receiver selector; local packet holds type/id and color. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int robot_color;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65296];
#define color_pkt (*( undefined4 * )( __frame + 0 ))
#define robot_type_byte (*( undefined1 * )( __frame + 4 ))
#define robot_id_byte (*( undefined1 * )( __frame + 5 ))

  protocol_sendcfg_receiver(sendcfg_ctx,recv_id,recv_version,recv_attr);
  robot_type_byte = sysparam_get_robottype();
  robot_id_byte = sysparam_get_robotid();
  protocol_send_v0(sendcfg_ctx,4,&robot_type_byte,2);
  robot_color = sysparam_get_robotcolor();
  color_pkt = 0;
  if (robot_color == 1) {
    color_pkt = 0xff000000;
  }
  else if (robot_color == 2) {
    color_pkt = 0xff00;
  }
  protocol_send_v0(sendcfg_ctx,5,&color_pkt,4);
  return;
}


