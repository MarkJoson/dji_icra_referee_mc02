/* 00430020 ntp_set_server_backup */

void ntp_set_server_backup(int server_addr)

{
  if (server_addr != g_ntp_server_backup) {
    g_ntp_server_changed = 1;
    g_ntp_server_backup = server_addr;
  }
  return;
}


