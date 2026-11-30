/* 00426714 mon_module_state_cb (was FUN_00426714) */
void mon_module_state_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426714");
void mon_module_state_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: module_idx is the normalized module; scratch_buf is reused for log text and local robo info. */
  char module_type_byte;
  int work_or_online;
  byte module_idx_byte;
  uint errno_val;
  uint module_idx;
  unsigned char __pad16[16]; unsigned char __frame[50];
#define scratch_buf (*( char * )( __frame + 0 ))
#define local_robot_byte1 (*( char * )( __frame + 1 ))

  work_or_online = RobotState_GetWorkMode();
  if (((work_or_online != 2) && (*(char *)(event_msg + 8) == -0x80)) &&
     (work_or_online = RobotCfgTab_GetValid(), work_or_online != 0)) {
    module_mon_apply_work_mode(2);
  }
  module_idx_byte = transform_idx_to_module_type(event_msg + 8);
  module_idx = (uint)module_idx_byte;
  if (module_idx_byte < 0x21) {
    RobotState_ModuleStateUpdate(module_idx,*(undefined1 *)(event_msg + 0xf));
    work_or_online = RobotState_ModuleIsOnLine(module_idx);
    if (work_or_online == 0) {
      RobotState_ModuleOnlineAdd(module_idx);
      if (module_idx < 0x21) {
        mon_module_online_handler(module_idx,event_msg);
      }
    }
    else if ((*(char *)(event_msg + 4) == -1) && (*(char *)(event_msg + 5) == -1)) {
      module_mon_send_robot_info(*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
                   *(byte *)(event_msg + 9) & 0x1f);
    }
    RobotState_ModuleCntSet(module_idx,0x32);
    work_or_online = camera_get_version();
    module_type_byte = *(char *)(event_msg + 8);
    if (((work_or_online == 0) && (module_type_byte == '\x06')) || (module_type_byte == -0x80)) {
      *(undefined1 *)(event_msg + 0xf) = 0;
    }
    if ((module_type_byte == '\x0e') && (*(char *)(event_msg + 0xf) == -0x50)) {
      *(undefined1 *)(event_msg + 0xf) = 0;
    }
    errno_val = (uint)*(byte *)(event_msg + 0xf);
    if (errno_val - 1 < 0x4f) {
      sprintf(&scratch_buf,"module_idx:%d errno:%d",module_idx,errno_val);
      debug_log(4,&scratch_buf);
    }
    else {
      module_state_errno_set(module_idx,errno_val);
      if (*(char *)(event_msg + 0xf) == '\0') {
        module_state_errno_fault_del(module_idx);
      }
      else {
        module_state_errno_fault_add();
      }
    }
    if (((*(char *)(event_msg + 8) == '\x0e') && ((*(byte *)(event_msg + 9) & 0xe0) == 0x20)) &&
       (((protocol_get_local_robo_info(&scratch_buf), *(char *)(event_msg + 4) != scratch_buf ||
         (*(char *)(event_msg + 5) != local_robot_byte1)) && (module_idx < 0x21)))) {
      mon_module_online_handler(module_idx,event_msg);
    }
  }
  return;
}


