/* 00443b6c stimer_get_id */

undefined4 stimer_get_id(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined4 *)(param_1 + 0xc);
}


