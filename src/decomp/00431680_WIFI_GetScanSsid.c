/* 00431680 WIFI_GetScanSsid */

undefined1 * WIFI_GetScanSsid(uint param_1)

{
  if ((param_1 & 0xff) < 0x10) {
    return &DAT_0048a060 + (param_1 & 0xff) * 0x20;
  }
  return (undefined1 *)0x0;
}


