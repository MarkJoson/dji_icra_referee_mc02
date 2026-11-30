/* 00443b04 stimer_get_expiry_tick */

undefined4 stimer_get_expiry_tick(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined4 *)(param_1 + 0x18);
}


