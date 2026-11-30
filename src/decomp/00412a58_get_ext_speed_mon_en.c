/* 00412a58 get_ext_speed_mon_en */

/* file-local function-mask constant */
#define k_fun_mask_ext_speed_mon 8 /* function-mask bit enabling the external speed monitor */

bool get_ext_speed_mon_en(void)

{
  bool enabled;
  
  enabled = false;
  if ((g_sysparam_fun_mask & k_fun_mask_ext_speed_mon) != 0) {
    if (2 < g_sysparam_robot_type - 1) {
      return g_sysparam_robot_type == 5;
    }
    enabled = true;
  }
  return enabled;
}


