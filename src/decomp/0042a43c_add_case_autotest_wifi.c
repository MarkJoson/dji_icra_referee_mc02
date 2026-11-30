/* 0042a43c add_case_autotest_wifi */

void add_case_autotest_wifi(void)

{
  DAT_00491888 = "autotest_wifi";
  DAT_0049188c = &DAT_00489c40;
  DAT_00491890 = &PTR_DAT_00489c30;
  DAT_00491894 = &DAT_00491884;
  DAT_00491898 = &DAT_00491880;
  DAT_0049189c = 5;
  DAT_0049189e = 1;
  DAT_004918a0 = 0;
  add_test_table_info(&DAT_00491888);
  return;
}


