/* 00439af8 wifi_scan_ssid */

undefined4 wifi_scan_ssid(int param_1,undefined2 param_2)

{
  undefined4 uVar1;
  char acStack_210 [516];
  
  if (param_1 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    memset(acStack_210,0,0x200);
    sprintf(acStack_210,
            "iwinfo wlan0 scan | grep -E \"SSID|Qua\" | sed  -e \'$!N;s/n\\n//\' -e \'s/\"\\n//\' -e \'/unknow/d\'   -e \'/RM-....-AREA/d\'  -e \'/RM-.....-AREA/d\' -e \'s/ESSID: \"//\' -e \'s/Si.*ty://\' -e \'s:/70::\' | awk \'{printf \"%%d %%s\\n\",$2,$1}\' | sort -r | awk \'{printf \"%%s\\n\",$2}\'|sed \'%d,$d\'"
            ,0x11);
    uVar1 = get_popen_result(acStack_210,param_1,param_2,1);
  }
  return uVar1;
}


