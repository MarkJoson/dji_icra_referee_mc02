extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 004446e0 add_test_table_info */

#define k_autotest_max_tests 0x1e /* test table capacity */

bool add_test_table_info(undefined4 test_entry)

{
  bool added;
  undefined4 *p_slot;
  
  if (!rm_quiet) dbgv("ati_p1",(unsigned)(uintptr_t)test_entry);
  /* Append a test-table entry while capacity remains. */
  added = g_autotest_test_cnt < k_autotest_max_tests;
  if (added) {
    p_slot = &g_autotest_test_tab + g_autotest_test_cnt;
    g_autotest_test_cnt = g_autotest_test_cnt + 1;
    *p_slot = test_entry; if (!rm_quiet) dbgv("ati_idx",g_autotest_test_cnt); if (!rm_quiet) dbgv("ati_slot",(unsigned)(uintptr_t)p_slot);
  }
  return added;
}


