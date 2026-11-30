/* LAB_00427e90 */

void server_if_timer_cb(void)

{
  g_com_server_if_fd = g_com_svrsock_fd;
  return;
}


