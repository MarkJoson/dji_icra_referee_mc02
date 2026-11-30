/* 0042f90c mon_camera_get_channel_2019_handler */

void mon_camera_get_channel_2019_handler(undefined4 cmd_ctx,int req_payload)

{
  camera_update_cur_channel(*(undefined1 *)(req_payload + 0xf));
  return;
}


