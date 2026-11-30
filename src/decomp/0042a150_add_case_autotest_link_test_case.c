/* 0042a150 add_case_autotest_link_test_case */

void add_case_autotest_link_test_case(void)

{
  DAT_004917c8 = "protocol_auto";
  DAT_004917cc = link_test_ops_cases;
  DAT_004917d0 = &PTR_DAT_00489950;
  DAT_004917d4 = &DAT_004917c4;
  DAT_004917d8 = &DAT_004917c0;
  DAT_004917dc = 8;
  DAT_004917de = 3;
  DAT_004917e0 = 0;
  memset(&DAT_004917f4,0,0x50);
  add_test_table_info(&DAT_004917c8);
  return;
}


