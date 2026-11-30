/* 00439b6c wifi_connect_ssid */

undefined4 wifi_connect_ssid(char *param_1,char *param_2,char param_3)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  undefined4 uVar1;
  char acStack_210 [512];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (getenv("RM_WATCH")) { unsigned sa; __asm__ volatile("move %0,$30":"=r"(sa)); dbgv("ws",sa + 620); while(access("/tmp/watch_go",0)!=0) sleepus(10000); }
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    uVar1 = 0xffffffff;
  }
  else {
    if (iw_enevt_thread_tidp == 0) {
      dbgv("pcreate",(unsigned)(wifi_event_catch_deamon)), pthread_create((pthread_t *)&iw_enevt_thread_tidp,(pthread_attr_t *)0x0,
                     wifi_event_catch_deamon,(void *)0x0);
    }
    gettimeofday((timeval *)&DAT_01897cd8,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g1",r); }
    memset(acStack_210,0,0x200); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_ms",r); }
    sprintf(acStack_210,
            "%s;%s;%s;echo \"network={\n                     scan_ssid=%d\n                     key_mgmt=WPA-PSK\n                     proto=RSN WPA\n                     pairwise=CCMP TKIP\n                     ssid=\\\"%s\\\"\n                     psk=\\\"%s\\\"\n                     }\" > /tmp/RM-wpa.conf&&%s"
            ,"killall -q  wpa_supplicant;killall -q  udhcpc","rm /tmp/RM-wpa.conf",
            "touch /tmp/RM-wpa.conf",(int)param_3,param_1,param_2,
            "wpa_supplicant -B -D nl80211 -i wlan0 -c /tmp/RM-wpa.conf");
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=exp_ra) dbgv("wc_spr",r); dbgv("wc_len",strlen(acStack_210)); }
    { unsigned r; __asm__ volatile("lw %0,-620($30)":"=r"(r)); dbgv("wc_pre",r); }
    fix_system(acStack_210); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_fx",r); }
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=exp_ra) dbgv("wc_fix",r); }
    gettimeofday((timeval *)&DAT_01897ce0,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g2",r); }
    gettimeofday((timeval *)&DAT_01897ce8,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g3",r); }
    gettimeofday((timeval *)&DAT_01897cf0,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g4",r); }
    DAT_01897cc6 = 1;
    DAT_0048a310 = 0xff;
    uVar1 = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=exp_ra){ dbgv("wc_ret",r); dbgv("wc_exp",exp_ra);} } return uVar1;
}


