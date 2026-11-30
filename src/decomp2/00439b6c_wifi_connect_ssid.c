/* 00439b6c wifi_connect_ssid */

undefined4 wifi_connect_ssid(char *param_1,char *param_2,char param_3)

{
  undefined4 uVar1;
  char acStack_210 [512];
  
  if ((param_1 == (char *)0x0) || (param_2 == (char *)0x0)) {
    uVar1 = 0xffffffff;
  }
  else {
    if (iw_enevt_thread_tidp == 0) {
      pthread_create((pthread_t *)&iw_enevt_thread_tidp,(pthread_attr_t *)0x0,
                     wifi_event_catch_deamon,(void *)0x0);
    }
    gettimeofday((timeval *)&DAT_01897cd8,(__timezone_ptr_t)0x0);
    memset(acStack_210,0,0x200);
    sprintf(acStack_210,
            "%s;%s;%s;echo \"network={\n                     scan_ssid=%d\n                     key_mgmt=WPA-PSK\n                     proto=RSN WPA\n                     pairwise=CCMP TKIP\n                     ssid=\\\"%s\\\"\n                     psk=\\\"%s\\\"\n                     }\" > /tmp/RM-wpa.conf&&%s"
            ,"killall -q  wpa_supplicant;killall -q  udhcpc","rm /tmp/RM-wpa.conf",
            "touch /tmp/RM-wpa.conf",(int)param_3,param_1,param_2,
            "wpa_supplicant -B -D nl80211 -i wlan0 -c /tmp/RM-wpa.conf");
    fix_system(acStack_210);
    gettimeofday((timeval *)&DAT_01897ce0,(__timezone_ptr_t)0x0);
    gettimeofday((timeval *)&DAT_01897ce8,(__timezone_ptr_t)0x0);
    gettimeofday((timeval *)&DAT_01897cf0,(__timezone_ptr_t)0x0);
    DAT_01897cc6 = 1;
    DAT_0048a310 = 0xff;
    uVar1 = 0;
  }
  return uVar1;
}


