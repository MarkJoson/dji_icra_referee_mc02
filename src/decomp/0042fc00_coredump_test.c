/* 0042fc00 coredump_test */

void coredump_test(void)

{
  int entry_zero_reg;
  
  *(undefined4 *)(entry_zero_reg + -1) = 1;
  return;
}


