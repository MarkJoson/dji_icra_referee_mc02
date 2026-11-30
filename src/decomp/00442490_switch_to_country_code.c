/* 00442490 switch_to_country_code */

#define k_cmd_buf_size 0x200 /* 512-byte shell command buffer */
#define k_country_code_mask 0xffff /* country code is a 16-bit value */

void switch_to_country_code(uint country_code)

{
  char cmd_buf [512];
  
  /* Capture begin time, run the country-switch insmod sequence, capture end time. */
  gettimeofday((timeval *)&g_wifi_country_code_begin_sec,(__timezone_ptr_t)0x0);
  memset(cmd_buf,0,k_cmd_buf_size);
  sprintf(cmd_buf,
          "%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;insmod /lib/modules/3.10.49/ath.ko default_country=%d;%s;%s;%s;%s"
          ,"killall -q  wpa_supplicant","killall -q  udhcpc","ifconfig wlan0 down","rmmod ath9k",
          "rmmod ath9k_common","rmmod ath9k_hw","rmmod ath","rmmod mac80211","rmmod cfg80211",
          "insmod /lib/modules/3.10.49/cfg80211","insmod /lib/modules/3.10.49/mac80211",
          country_code & k_country_code_mask,"insmod /lib/modules/3.10.49/ath9k_hw.ko",
          "insmod /lib/modules/3.10.49/ath9k_common.ko","insmod /lib/modules/3.10.49/ath9k.ko",
          "ifconfig wlan0 up");
  fix_system(cmd_buf);
  gettimeofday((timeval *)&g_wifi_country_code_end_sec,(__timezone_ptr_t)0x0);
  return;
}


