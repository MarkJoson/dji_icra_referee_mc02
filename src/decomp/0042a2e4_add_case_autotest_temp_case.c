/* 0042a2e4 add_case_autotest_temp_case */

void add_case_autotest_temp_case(void)

{
  p_autotest_temp_name = "autotest_temp";
  p_autotest_temp_ops_cases = power_ops_cases;
  p_autotest_temp_obs = &power_obses;
  p_autotest_temp_ops_bitmap_ptr = &g_autotest_temp_ops_bitmap;
  p_autotest_temp_obs_bitmap_ptr = &g_autotest_temp_obs_bitmap;
  g_autotest_temp_ops_count = 5;
  g_autotest_temp_obs_count = 4;
  g_autotest_temp_reserved = 0;
  add_test_table_info(&p_autotest_temp_name);
  return;
}


