/* 00439880 wifi_set_ip */

void wifi_set_ip(char *param_1)

{
  char *pcVar1;
  char acStack_88 [128];
  
  if (param_1 == (char *)0x0) {
    pcVar1 = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(acStack_88,0,0x80);
    sprintf(acStack_88,"ifconfig wlan0 %s",param_1);
    pcVar1 = acStack_88;
  }
  fix_system(pcVar1);
  return;
}


