/* 0042f924 mon_camera_force_set_channel */

void mon_camera_force_set_channel(undefined1 param_1)

{
  DAT_0048a030 = param_1;
  camera_update_channel();
  return;
}


