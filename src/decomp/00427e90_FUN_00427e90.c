/* 00427e90 server_if_timer_cb (was FUN_00427e90) */
void server_if_timer_cb(void) __asm__("FUN_00427e90");
void server_if_timer_cb(void)

{
  g_com_server_if_fd = g_com_svrsock_fd;
  return;
}


