/* 00439af8 wifi_scan_ssid */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_scan_ssid(int scan_out,undefined2 scan_out_size)

{
  undefined4 status;
  char cmd_buf [516];
  
  if (scan_out == 0) {
    status = 0xffffffff;
  }
  else {
    memset(cmd_buf,0,0x200);
    sprintf(cmd_buf,
            "iwinfo wlan0 scan | grep -E \"SSID|Qua\" | sed  -e \'$!N;s/n\\n//\' -e \'s/\"\\n//\' -e \'/unknow/d\'   -e \'/RM-....-AREA/d\'  -e \'/RM-.....-AREA/d\' -e \'s/ESSID: \"//\' -e \'s/Si.*ty://\' -e \'s:/70::\' | awk \'{printf \"%%d %%s\\n\",$2,$1}\' | sort -r | awk \'{printf \"%%s\\n\",$2}\'|sed \'%d,$d\'"
            ,0x11);
    status = get_popen_result(cmd_buf,scan_out,scan_out_size,1);
  }
  return status;
}


