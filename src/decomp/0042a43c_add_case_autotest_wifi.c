/* 0042a43c add_case_autotest_wifi */

void add_case_autotest_wifi(void)

{
  p_autotest_wifi_name = "autotest_wifi";
  p_autotest_wifi_ops_cases = &k_autotest_wifi_ops_cases;
  p_autotest_wifi_obs = &p_autotest_wifi_observables;
  p_autotest_wifi_ops_bitmap_ptr = &g_autotest_wifi_ops_bitmap;
  p_autotest_wifi_obs_bitmap_ptr = &g_autotest_wifi_obs_bitmap;
  g_autotest_wifi_ops_count = 5;
  g_autotest_wifi_obs_count = 1;
  g_autotest_wifi_reserved = 0;
  add_test_table_info(&p_autotest_wifi_name);
  return;
}


