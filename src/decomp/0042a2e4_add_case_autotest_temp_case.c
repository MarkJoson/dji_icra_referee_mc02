/* 0042a2e4 add_case_autotest_temp_case */

void add_case_autotest_temp_case(void)

{
  DAT_00491858 = "autotest_temp";
  DAT_0049185c = power_ops_cases;
  DAT_00491860 = &power_obses;
  DAT_00491864 = &DAT_00491854;
  DAT_00491868 = &DAT_00491850;
  DAT_0049186c = 5;
  DAT_0049186e = 4;
  DAT_00491870 = 0;
  add_test_table_info(&DAT_00491858);
  return;
}


