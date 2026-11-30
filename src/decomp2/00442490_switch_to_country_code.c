/* 00442490 switch_to_country_code */

void switch_to_country_code(uint param_1)

{
  char acStack_208 [512];
  
  gettimeofday((timeval *)&DAT_01897cc8,(__timezone_ptr_t)0x0);
  memset(acStack_208,0,0x200);
  sprintf(acStack_208,
          "%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;insmod /lib/modules/3.10.49/ath.ko default_country=%d;%s;%s;%s;%s"
          ,"killall -q  wpa_supplicant","killall -q  udhcpc","ifconfig wlan0 down","rmmod ath9k",
          "rmmod ath9k_common","rmmod ath9k_hw","rmmod ath","rmmod mac80211","rmmod cfg80211",
          "insmod /lib/modules/3.10.49/cfg80211","insmod /lib/modules/3.10.49/mac80211",
          param_1 & 0xffff,"insmod /lib/modules/3.10.49/ath9k_hw.ko",
          "insmod /lib/modules/3.10.49/ath9k_common.ko","insmod /lib/modules/3.10.49/ath9k.ko",
          "ifconfig wlan0 up");
  fix_system(acStack_208);
  gettimeofday((timeval *)&DAT_01897cd0,(__timezone_ptr_t)0x0);
  return;
}


