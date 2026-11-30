/* 004134e8 robot_cfg_tab_update_handle (was FUN_004134e8) */
/* event_id: unused; payload: 0x23 robot-config data; update_rv: update result */

void robot_cfg_tab_update_handle(undefined4 event_id,int payload) __asm__("FUN_004134e8");
void robot_cfg_tab_update_handle(undefined4 event_id,int payload)

{
  int update_rv;
  
  RobotCfgTab_SetValid(1);
  update_rv = RobotCfgTab_Update(payload + 0xf);
  if (update_rv == 0) {
    robot_cfg_tab_commit(payload);
    return;
  }
  return;
}


