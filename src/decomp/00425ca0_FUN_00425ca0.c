/* 00425ca0 module_mon_send_kick_out_state (was FUN_00425ca0) */
#define k_kick_cmd_state 0x1705
#define k_kick_cmd_pose 0x1706
#define k_kick_msg_type 0xe
void module_mon_send_kick_out_state(undefined1 kick_state) __asm__("FUN_00425ca0");
void module_mon_send_kick_out_state(undefined1 kick_state)

{
  /* wave 2: kick_state is sent on cmd 0x1705; kick_pose_pkt holds the three pose floats for cmd 0x1706. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 *p_align_tail;
  uint align_off;
  uint *p_align_word;
  char robot_id;
  uint pose_z_bits;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[5929];
#define kick_pose_pkt (*( undefined1 (*)[3] )( __frame + 0 ))
#define kick_pose_x (*( undefined4 * )( __frame + 3 ))
#define kick_pose_y (*( undefined4 * )( __frame + 7 ))
#define kick_pose_z (*( undefined4 * )( __frame + 11 ))
#define kick_state_byte (*( undefined1 * )( __frame + 20 ))
#define kick_robot_id (*( byte * )( __frame + 21 ))
#define kick_msg_type (*( undefined1 * )( __frame + 22 ))

  undefined1 pose_stage [5];

  robot_id = sysparam_get_robotid();
  kick_msg_type = k_kick_msg_type;
  kick_robot_id = robot_id - 1;
  kick_state_byte = kick_state;
  if ((6 < kick_robot_id) && (kick_robot_id = robot_id + 0xa2, 6 < (byte)(robot_id + 0x9bU))) {
    kick_state_byte = 3;
    kick_robot_id = 0;
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0xe,0,0);
  protocol_send_v0(sendcfg_ctx,k_kick_cmd_state,&kick_state_byte,3);
  kick_pose_pkt[0] = kick_state;
  kick_pose_x = HOST_ENDIAN_FLOAT(0);
  kick_pose_y = HOST_ENDIAN_FLOAT(k_kickout_mode_cfg_30_f);
  kick_pose_z = HOST_ENDIAN_FLOAT(0);
  pose_z_bits = HOST_ENDIAN_FLOAT(k_kickout_mode_cfg_15_f);
  align_off = (uint)pose_stage & 3;
  p_align_word = (uint *)(pose_stage + -align_off);
  *p_align_word = *p_align_word & -1 << (4 - align_off) * 8 | pose_z_bits >> align_off * 8;
  p_align_tail = pose_stage + 3;
  align_off = (uint)p_align_tail & 3;
  *(uint *)(p_align_tail + -align_off) =
       *(uint *)(p_align_tail + -align_off) & 0xffffffffU >> (align_off + 1) * 8 | pose_z_bits << (3 - align_off) * 8;
  protocol_sendcfg_receiver(sendcfg_ctx,0xe,1,0);
  protocol_send_v0(sendcfg_ctx,k_kick_cmd_pose,kick_pose_pkt,0x13);
  return;
}


