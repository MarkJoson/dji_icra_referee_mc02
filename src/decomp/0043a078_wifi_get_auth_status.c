/* 0043a078 wifi_get_auth_status */
/* Renamed: lVar1 -> now_ms, iVar2 -> auth_status, uVar3 -> elapsed_ms, uVar4 -> now_lo, local_10 -> wifi_auth_timeval */
#define k_wifi_auth_max_age_ms 10000
#define k_wifi_auth_status_valid 0xfe

/* WARNING: Removing unreachable block (ram,0x0043a0c8) */

int wifi_get_auth_status(void)

{
  longlong now_ms;
  int auth_status;
  uint elapsed_ms;
  uint now_lo;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define wifi_auth_timeval (*( timeval * )( __frame + 0 )) /* was local_10 */
  auth_status = g_wifi_auth_status;
  if (g_wifi_auth_status == 0) {
    gettimeofday(&wifi_auth_timeval,(__timezone_ptr_t)0x0);
    now_ms = (longlong)wifi_auth_timeval.tv_sec * 1000 + (longlong)(wifi_auth_timeval.tv_usec / 1000);
    now_lo = (uint)now_ms;
    elapsed_ms = now_lo - g_wifi_event_time_ms_lo;
    if (((int)((ulonglong)now_ms >> 0x20) - g_wifi_event_time_ms_hi != (uint)(now_lo < elapsed_ms)) ||
       (auth_status = k_wifi_auth_status_valid, k_wifi_auth_max_age_ms < elapsed_ms)) {
      auth_status = 0;
    }
  }
  return auth_status;
}


