/* LAB_00412d00 */

void speed_mon_angle_info_handle(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&g_game_chassis_pose_x)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  (&g_game_chassis_pose_y)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x13);
  (&g_game_chassis_pose_theta)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x17);
  return;
}


