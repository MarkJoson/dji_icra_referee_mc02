/* 0042a228 case_autotest_temp_loop */

void case_autotest_temp_loop(void)

{
  undefined4 chassis_rounded;
  undefined4 gimbal_rounded;
  undefined4 shooter_rounded;
  
  chassis_rounded = __addsf3(chassis_power,k_common_round_half_f);
  chassis_power = chassis_rounded;
  gimbal_rounded = __addsf3(gimbal_power,k_common_round_half_f);
  gimbal_power = gimbal_rounded;
  shooter_rounded = __addsf3(shooter_power,k_common_round_half_f);
  shooter_power = shooter_rounded;
  obse_str = chassis_rounded;
  g_autotest_temp_gimbal_value = __addsf3(gimbal_rounded,k_ui_cap_info_unit_f);
  g_autotest_temp_shooter_value = __addsf3(shooter_rounded,k_autotest_temp_shooter_step);
  return;
}


