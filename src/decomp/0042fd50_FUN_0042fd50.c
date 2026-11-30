/* 0042fd50 ntp_build_ps_cmd (was FUN_0042fd50) */
void ntp_build_ps_cmd(char *cmd_buf,uint server_main,uint server_backup) __asm__("FUN_0042fd50");
void ntp_build_ps_cmd(char *cmd_buf,uint server_main,uint server_backup)

{
  uint ip_octet2;
  uint ip_octet3;
  
  ip_octet3 = server_main >> 0x10 & 0xff;
  ip_octet2 = server_main >> 8 & 0xff;
  if (server_main == server_backup) {
    snprintf(cmd_buf,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d\" | grep -v \"grep\"",server_main >> 0x18,
             ip_octet3,ip_octet2,server_main & 0xff);
  }
  else {
    snprintf(cmd_buf,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d -p %d.%d.%d.%d\" | grep -v \"grep\"",
             server_main >> 0x18,ip_octet3,ip_octet2,server_main & 0xff,server_backup >> 0x18,server_backup >> 0x10 & 0xff,
             server_backup >> 8 & 0xff,server_backup & 0xff);
  }
  return;
}


