/* 00430594 power_mgr_get_power */

undefined4 power_mgr_get_power(int param_1)

{
  if (param_1 == 1) {
    return DAT_00492228;
  }
  if (param_1 == 0) {
    return DAT_00492218;
  }
  if (param_1 == 2) {
    return DAT_00492238;
  }
  return 0;
}


