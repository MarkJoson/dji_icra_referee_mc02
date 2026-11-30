/* 00443ab8 stimer_set_period_tick */

void stimer_set_period_tick(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0x14) = param_2;
  }
  return;
}


