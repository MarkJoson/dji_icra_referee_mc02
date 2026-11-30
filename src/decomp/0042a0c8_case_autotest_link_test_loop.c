/* 0042a0c8 case_autotest_link_test_loop */

void case_autotest_link_test_loop(void)

{
  void *copy_ptr;
  undefined1 results_buf [80];
  
  if (g_autotest_link_test_handle != 0) {
    protocol_link_test_get_results(results_buf);
    copy_ptr = memcpy(&g_autotest_link_test_results,results_buf,0x50);
    if ((*(int_u *)((int)copy_ptr + 0x24) == g_autotest_link_test_expected_code) && (*(int_u *)((int)copy_ptr + 0x3c) == 0)) {
      protocol_link_test_relase(g_autotest_link_test_handle);
      g_autotest_link_test_handle = 0;
    }
  }
  return;
}


