/* 0042f5c4 camera_update_cur_channel */

undefined4 camera_update_cur_channel(char channel)

{
  if (g_camera_cur_channel == channel) {
    return 0;
  }
  g_camera_cur_channel = channel;
  return 1;
}


