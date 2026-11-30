/* 0042f60c camera_update_channel */

void camera_update_channel(void)

{
  g_camera_setted_channel = camera_get_vtm_channel();
  return;
}


