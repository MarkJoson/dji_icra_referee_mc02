/* 0042a0c8 case_autotest_link_test_loop */

void case_autotest_link_test_loop(void)

{
  void *pvVar1;
  undefined1 auStack_58 [80];
  
  if (DAT_00491844 != 0) {
    protocol_link_test_get_results(auStack_58);
    pvVar1 = memcpy(&DAT_004917f4,auStack_58,0x50);
    if ((*(int_u *)((int)pvVar1 + 0x24) == DAT_004917e4) && (*(int_u *)((int)pvVar1 + 0x3c) == 0)) {
      protocol_link_test_relase(DAT_00491844);
      DAT_00491844 = 0;
    }
  }
  return;
}


