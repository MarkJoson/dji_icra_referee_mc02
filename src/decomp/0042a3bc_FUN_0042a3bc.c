/* 0042a3bc case_autotest_wifi_scan (was FUN_0042a3bc) */
void case_autotest_wifi_scan(undefined4 unused,undefined1 *status_out,undefined2 *reply_len) __asm__("FUN_0042a3bc");
void case_autotest_wifi_scan(undefined4 unused,undefined1 *status_out,undefined2 *reply_len)

{
  int scan_status;
  undefined1 result;
  int next_idx;
  
  WIFI_StartScanSsid();
  scan_status = WIFI_GetScanStatus();
  result = 1;
  if (scan_status == 2) {
    scan_status = 0;
    do {
      next_idx = scan_status + 1;
      WIFI_GetScanSsid(scan_status);
      scan_status = next_idx;
    } while (next_idx != 0x10);
    result = 0;
  }
  *reply_len = 1;
  *status_out = result;
  return;
}


