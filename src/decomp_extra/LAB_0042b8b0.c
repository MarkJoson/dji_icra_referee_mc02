/* LAB_0042b8b0 */

void ui_shoot_data_store_cb(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&g_angle_info_angle0_tab)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  *(undefined4 *)(&g_angle_info_angle1_tab + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0x13);
  *(undefined4 *)(&g_angle_info_angle2_tab + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0xf);
  return;
}


