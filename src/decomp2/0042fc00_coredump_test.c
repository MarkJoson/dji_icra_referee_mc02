/* 0042fc00 coredump_test */

void coredump_test(void)

{
  int in_zero;
  
  *(undefined4 *)(in_zero + -1) = 1;
  return;
}


