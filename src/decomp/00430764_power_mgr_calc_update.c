/* 00430764 power_mgr_calc_update */

undefined4 power_mgr_calc_update(void)

{
  int cmp_result;
  undefined4 power_buffer_f;
  undefined4 limit_f;
  undefined1 level_coef;
  int power_limit_i;
  
  power_buffer_f = g_power_mgr_power_buffer0;
  power_limit_i = (int)powerCalc;
  if (power_limit_i < 1) {
    g_power_mgr_calc_buffer = __floatsisf((int)g_power_mgr_calc_limit);
    return 0;
  }
  g_power_mgr_calc_buffer = g_power_mgr_power_buffer0;
  cmp_result = __lesf2(g_power_mgr_power_buffer0,0);
  if (0 < cmp_result) {
    g_power_mgr_hurt_percent = 0;
    limit_f = __floatsisf((int)g_power_mgr_calc_limit);
    power_limit_i = __gtsf2(power_buffer_f,limit_f);
    if (power_limit_i < 1) {
      return 0;
    }
    g_power_mgr_calc_buffer = limit_f;
    return 0;
  }
  power_buffer_f = __floatsisf(power_limit_i);
  limit_f = __subsf3(g_power_mgr_power0,power_buffer_f);
  limit_f = __mulsf3(limit_f,k_common_percent_scale_100);
  power_buffer_f = __divsf3(limit_f,power_buffer_f);
  limit_f = __floatsisf(g_power_mgr_level_thr2);
  power_limit_i = __gtsf2(power_buffer_f,limit_f);
  if (power_limit_i < 1) {
    limit_f = __floatsisf(g_power_mgr_level_thr1);
    power_limit_i = __gtsf2(power_buffer_f,limit_f);
    if (power_limit_i < 1) {
      limit_f = __floatsisf(g_power_mgr_level_thr0);
      power_limit_i = __gtsf2(power_buffer_f,limit_f);
      if (power_limit_i < 1) {
        return 1;
      }
      level_coef = g_power_mgr_level_coef0;
    }
    else {
      level_coef = g_power_mgr_level_coef1;
    }
  }
  else {
    level_coef = g_power_mgr_level_coef2;
  }
  power_buffer_f = __floatsisf(level_coef);
  g_power_mgr_hurt_percent = __mulsf3(power_buffer_f,k_power_mgr_scale_0_1);
  return 1;
}


