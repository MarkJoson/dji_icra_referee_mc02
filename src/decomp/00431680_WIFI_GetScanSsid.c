/* 00431680 WIFI_GetScanSsid */

undefined1 * WIFI_GetScanSsid(uint ssid_index)

{
  if ((ssid_index & 0xff) < 0x10) {
    return &g_wifi_scan_ssid_buf + (ssid_index & 0xff) * 0x20;
  }
  return (undefined1 *)0x0;
}


