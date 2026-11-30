/* 00443a6c stimer_get_period_tick */

undefined4 stimer_get_period_tick(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined4 *)(param_1 + 0x14);
}


