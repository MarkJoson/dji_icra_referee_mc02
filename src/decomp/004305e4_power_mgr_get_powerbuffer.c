/* 004305e4 power_mgr_get_powerbuffer */

undefined4 power_mgr_get_powerbuffer(int param_1)

{
  if (param_1 == 1) {
    return DAT_0049222c;
  }
  if (param_1 == 0) {
    return DAT_0049221c;
  }
  if (param_1 == 2) {
    return DAT_0049223c;
  }
  return 0;
}


