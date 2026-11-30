/* 00439190 display_total_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void display_total_info(char debug_level,uint atca_status,char *label,int data,byte data_len)

{
  bool loop_flag;
  int data_idx;
  uint len;
  char hex_buf [20];
  
  len = (uint)data_len;
  if ((debug_flag == debug_level) || (debug_level == '\0')) {
    sprintf(&g_display_info_buf,"atca_status=%02x ",atca_status & 0xff);
    if (label != (char *)0x0) {
      strncat(&g_display_info_buf,label,0x1ff);
    }
    if ((data != 0) && (len != 0)) {
      data_idx = 0;
      loop_flag = len != 0;
      while (loop_flag) {
        sprintf(hex_buf,"%02x ",(uint)*(byte *)(data + data_idx));
        data_idx = data_idx + 1;
        strcat(&g_display_info_buf,hex_buf);
        loop_flag = data_idx < (int)len;
      }
    }
    strcat(&g_display_info_buf,"\r\n");
    printf(&g_display_info_buf);
  }
  return;
}


