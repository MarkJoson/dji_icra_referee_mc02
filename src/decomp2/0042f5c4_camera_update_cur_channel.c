/* 0042f5c4 camera_update_cur_channel */

undefined4 camera_update_cur_channel(char param_1)

{
  if (DAT_004921ec == param_1) {
    return 0;
  }
  DAT_004921ec = param_1;
  return 1;
}


