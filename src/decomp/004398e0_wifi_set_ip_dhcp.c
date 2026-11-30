/* 004398e0 wifi_set_ip_dhcp */

void wifi_set_ip_dhcp(char *param_1)

{
  char *pcVar1;
  char acStack_88 [128];
  
  if (param_1 == (char *)0x0) {
    pcVar1 = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(acStack_88,0,0x80);
    snprintf(acStack_88,0x80,"udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R -H %s",param_1);
    pcVar1 = acStack_88;
  }
  fix_system(pcVar1);
  return;
}


