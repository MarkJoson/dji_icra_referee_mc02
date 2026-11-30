/* 00439b6c wifi_connect_ssid */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_connect_ssid(char *ssid,char *psk,char scan_ssid)

{ extern void dbgv(const char*,unsigned); unsigned expected_ra;
  undefined4 status;
  char cmd_buf [512];
  
  { __asm__ volatile("move %0,$31":"=r"(expected_ra)); }
  if (getenv("RM_WATCH")) { unsigned sa; __asm__ volatile("move %0,$30":"=r"(sa)); dbgv("ws",sa + 620); while(access("/tmp/watch_go",0)!=0) sleepus(10000); }
  if ((ssid == (char *)0x0) || (psk == (char *)0x0)) {
    status = 0xffffffff;
  }
  else {
    if (iw_enevt_thread_tidp == 0) {
      dbgv("pcreate",(unsigned)(wifi_event_catch_deamon)), pthread_create((pthread_t *)&iw_enevt_thread_tidp,(pthread_attr_t *)0x0,
                     wifi_event_catch_deamon,(void *)0x0);
    }
    gettimeofday((timeval *)&g_wifi_connect_begin_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g1",r); }
    memset(cmd_buf,0,0x200); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_ms",r); }
    sprintf(cmd_buf,
            "%s;%s;%s;echo \"network={\n                     scan_ssid=%d\n                     key_mgmt=WPA-PSK\n                     proto=RSN WPA\n                     pairwise=CCMP TKIP\n                     ssid=\\\"%s\\\"\n                     psk=\\\"%s\\\"\n                     }\" > /tmp/RM-wpa.conf&&%s"
            ,"killall -q  wpa_supplicant;killall -q  udhcpc","rm /tmp/RM-wpa.conf",
            "touch /tmp/RM-wpa.conf",(int)scan_ssid,ssid,psk,
            "wpa_supplicant -B -D nl80211 -i wlan0 -c /tmp/RM-wpa.conf");
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra) dbgv("wc_spr",r); dbgv("wc_len",strlen(cmd_buf)); }
    { unsigned r; __asm__ volatile("lw %0,-620($30)":"=r"(r)); dbgv("wc_pre",r); }
    fix_system(cmd_buf); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_fx",r); }
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra) dbgv("wc_fix",r); }
    gettimeofday((timeval *)&g_wifi_connect_end_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g2",r); }
    gettimeofday((timeval *)&g_wifi_udhcp_begin_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g3",r); }
    gettimeofday((timeval *)&g_wifi_udhcp_end_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g4",r); }
    g_wifi_connect_done = 1;
    g_wifi_auth_status = 0xff;
    status = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra){ dbgv("wc_ret",r); dbgv("wc_exp",expected_ra);} } return status;
}


