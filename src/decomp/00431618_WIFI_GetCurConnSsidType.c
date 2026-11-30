/* 00431618 WIFI_GetCurConnSsidType */

undefined4 WIFI_GetCurConnSsidType(void)

{
  if (getenv("RM_WIFI")) return 1;
  return DAT_0048a054;
}


