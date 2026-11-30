/* 0042a150 add_case_autotest_link_test_case */

void add_case_autotest_link_test_case(void)

{
  p_autotest_link_test_name = "protocol_auto";
  p_autotest_link_test_ops_cases = link_test_ops_cases;
  p_autotest_link_test_obs = &p_autotest_link_test_observables;
  p_autotest_link_test_ops_bitmap_ptr = &g_autotest_link_test_ops_bitmap;
  p_autotest_link_test_obs_bitmap_ptr = &g_autotest_link_test_obs_bitmap;
  g_autotest_link_test_ops_count = 8;
  g_autotest_link_test_obs_count = 3;
  g_autotest_link_test_reserved = 0;
  memset(&g_autotest_link_test_results,0,0x50);
  add_test_table_info(&p_autotest_link_test_name);
  return;
}


