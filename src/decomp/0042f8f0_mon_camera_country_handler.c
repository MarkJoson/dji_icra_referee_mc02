/* 0042f8f0 mon_camera_country_handler */

void mon_camera_country_handler(undefined4 cmd_ctx,int req_payload)

{
  g_camera_country_code = (uint)*(byte *)(req_payload + 0xf);
  g_camera_version = 1;
  return;
}


