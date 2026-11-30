/* 0041c4e8 set_ui_refresh_stop */

void set_ui_refresh_stop(undefined1 stop_flag) /* stop_flag: value stored in g_ui_refresh_stopped */

{
  g_ui_refresh_stopped = stop_flag;
  return;
}


