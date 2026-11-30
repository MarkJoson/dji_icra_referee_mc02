/* 00443acc stimer_set_period_ms */

void stimer_set_period_ms(int param_1,uint param_2)

{
  if (param_1 != 0) {
    if (DAT_0048a584 == 0) {
      trap(0x1c00);
    }
    *(uint *)(param_1 + 0x14) = param_2 / DAT_0048a584 + (uint)(param_2 % DAT_0048a584 != 0);
  }
  return;
}


