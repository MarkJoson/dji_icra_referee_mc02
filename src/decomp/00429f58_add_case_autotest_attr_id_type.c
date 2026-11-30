/* 00429f58 add_case_autotest_attr_id_type */

void add_case_autotest_attr_id_type(void)

{
  p_autotest_attr_id_type_name = "autotest_attr_id_type";
  p_autotest_attr_id_type_ops_cases = &k_autotest_attr_id_type_ops_cases;
  p_autotest_attr_id_type_obs = &p_autotest_attr_id_type_observables;
  p_autotest_attr_id_type_ops_bitmap_ptr = &g_autotest_attr_id_type_ops_bitmap;
  p_autotest_attr_id_type_obs_bitmap_ptr = &g_autotest_attr_id_type_obs_bitmap;
  g_autotest_attr_id_type_ops_count = 2;
  g_autotest_attr_id_type_obs_count = 2;
  g_autotest_attr_id_type_reserved = 0;
  add_test_table_info(&p_autotest_attr_id_type_name);
  return;
}


