/* 0042f918 mon_camera_get_channel_2018_handler */

void mon_camera_get_channel_2018_handler(undefined4 cmd_ctx,int req_payload)

{
  camera_update_cur_channel(*(undefined1 *)(req_payload + 0x10));
  return;
}


