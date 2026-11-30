/* 0042ff6c ntp_init */

void ntp_init(in_addr_t server_main,in_addr_t server_backup)

{
  if (server_main == 0) {
    server_main = inet_addr("192.168.1.2");
  }
  g_ntp_server_main = server_main;
  if (server_backup == 0) {
    server_backup = inet_addr("192.168.1.1");
  }
  g_ntp_server_backup = server_backup;
  if (g_ntp_thread == 0) {
    dbgv("pcreate",(unsigned)(ntp_monitor_thread)), pthread_create((pthread_t *)&g_ntp_thread,(pthread_attr_t *)0x0,ntp_monitor_thread,(void *)0x0);
    return;
  }
  return;
}


