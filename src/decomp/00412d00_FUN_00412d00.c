/* 00412d00 speed_mon_angle_info_handle (was FUN_00412d00) */
/* event_id: unused; payload: speed-monitor angle data; pose_index: pose slot */

void speed_mon_angle_info_handle(undefined4 event_id,int payload) __asm__("FUN_00412d00");
void speed_mon_angle_info_handle(undefined4 event_id,int payload)

{
  uint pose_index;
  
  pose_index = *(byte *)(payload + 9) & 0x1f;
  if (pose_index < 3) {
    (&g_game_chassis_pose_x)[pose_index * 3] = *(undefined4 *)(payload + 0xf);
  }
  (&g_game_chassis_pose_y)[pose_index * 3] = *(undefined4 *)(payload + 0x13);
  (&g_game_chassis_pose_theta)[pose_index * 3] = *(undefined4 *)(payload + 0x17);
  return;
}


