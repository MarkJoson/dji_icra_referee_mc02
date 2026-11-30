/* 00430360 power_mgr_config */

void power_mgr_config(int param_1,undefined1 param_2)

{
  mon_power_mgr_switch_current_update();
  if (param_1 == 1) {
    DAT_0048a045 = param_2;
  }
  else if (param_1 == 0) {
    DAT_0048a044 = param_2;
  }
  else if (param_1 == 2) {
    PTR_DAT_0048a046._0_1_ = param_2;
  }
  return;
}


