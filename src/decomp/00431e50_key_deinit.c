/* 00431e50 key_deinit */

void key_deinit(void)

{
  gpio_unexport(0xe);
  gpio_unexport(0x10);
  gpio_unexport(0xb);
  gpio_unexport(0xc);
  return;
}


