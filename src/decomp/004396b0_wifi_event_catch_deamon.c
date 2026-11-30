/* 004396b0 wifi_event_catch_deamon */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

/* WARNING: Removing unreachable block (ram,0x00439790) */

void wifi_event_catch_deamon(void)

{
  longlong event_time_ms;
  int event_reason;
  FILE *iw_pipe;
  char *match_ptr;
  size_t reason_len;
  undefined **reason_entry;
  char *reason_str;
  char line_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define tv_now (*( timeval * )( __frame + 0 ))
#define reason_value (*( int (*)[2] )( __frame + 8 ))

  iw_pipe = popen("iw event","r");
  event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
  event_reason = g_wifi_auth_status;
LAB_00439714:
  do {
    do {
      g_wifi_auth_status = event_reason;
      g_wifi_event_time_ms_hi = (undefined4)((ulonglong)event_time_ms >> 0x20);
      g_wifi_event_time_ms_lo = (undefined4)event_time_ms;
      match_ptr = fgets(line_buf,0x200,iw_pipe);
      event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
      event_reason = g_wifi_auth_status;
    } while (match_ptr == (char *)0x0);
    reason_value[0] = 0;
    reason_entry = &p_wifi_event_reason_table;
    do {
      event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
      event_reason = g_wifi_auth_status;
      if (reason_entry == (undefined **)&k_sha256_round_constants) goto LAB_00439714;
      reason_str = *reason_entry;
      match_ptr = strstr(line_buf,reason_str);
      reason_entry = reason_entry + 1;
    } while (match_ptr == (char *)0x0);
    reason_len = strlen(reason_str);
    sscanf(match_ptr + reason_len,"%d",reason_value);
    event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
    event_reason = reason_value[0];
    if (reason_value[0] == 0) {
      gettimeofday(&tv_now,(__timezone_ptr_t)0x0);
      event_time_ms = (longlong)tv_now.tv_sec * 1000 + (longlong)(tv_now.tv_usec / 1000);
      event_reason = reason_value[0];
    }
  } while( true );
}


