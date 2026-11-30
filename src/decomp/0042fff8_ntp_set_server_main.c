/* 0042fff8 ntp_set_server_main */

void ntp_set_server_main(int server_addr)

{
  if (server_addr != g_ntp_server_main) {
    g_ntp_server_changed = 1;
    g_ntp_server_main = server_addr;
  }
  return;
}


