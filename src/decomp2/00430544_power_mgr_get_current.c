/* 00430544 power_mgr_get_current */

undefined4 power_mgr_get_current(int param_1)

{
  if (param_1 == 1) {
    return DAT_00492224;
  }
  if (param_1 == 0) {
    return DAT_00492214;
  }
  if (param_1 == 2) {
    return DAT_00492234;
  }
  return 0;
}


