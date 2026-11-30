/* 004304f4 power_mgr_get_voltage */

undefined4 power_mgr_get_voltage(int param_1)

{
  if (param_1 == 1) {
    return DAT_00492220;
  }
  if (param_1 == 0) {
    return DAT_00492210;
  }
  if (param_1 == 2) {
    return DAT_00492230;
  }
  return 0;
}


