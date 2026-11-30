/* 0042fe70 ntp_monitor_thread (was FUN_0042fe70) */
void ntp_monitor_thread(void) __asm__("FUN_0042fe70");
void ntp_monitor_thread(void)

{
  bool grace_active;
  int popen_result;
  uint grace_sec;
  undefined1 ps_cmd_buf [256];
  char start_cmd_buf [256];
  
  ntp_build_ps_cmd(ps_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
  grace_sec = 0;
  ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
  system(start_cmd_buf);
  grace_active = true;
  do {
    if (grace_active) {
      grace_sec = grace_sec + 1;
    }
    else {
      popen_result = get_popen_result(ps_cmd_buf,start_cmd_buf,0x100,0);
      grace_sec = 0;
      if (popen_result == 0) {
        system("killall ntpd");
        ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
        system(start_cmd_buf);
      }
    }
    if (g_ntp_server_changed != '\0') {
      system("killall ntpd");
      ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
      system(start_cmd_buf);
      ntp_build_ps_cmd(ps_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
      g_ntp_server_changed = '\0';
    }
    sleep(1);
    grace_active = grace_sec < 0xb;
  } while( true );
}


