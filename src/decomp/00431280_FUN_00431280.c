/* 00431280 wifi_decode_ssid (was FUN_00431280) */
void wifi_decode_ssid(int out_buf,int in_buf,int len) __asm__("FUN_00431280");
void wifi_decode_ssid(int out_buf,int in_buf,int len)

{
  int idx;
  
  for (idx = 0; idx != len; idx = idx + 1) {
    *(char *)(out_buf + idx) = *(char *)(in_buf + idx) + -3;
  }
  *(char *)(out_buf + idx) = '\0';
  return;
}


