/* 0042f924 mon_camera_force_set_channel */

void mon_camera_force_set_channel(undefined1 channel)

{
  g_camera_force_channel = channel;
  camera_update_channel();
  return;
}


