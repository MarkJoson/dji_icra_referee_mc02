/* 00443b50 stimer_get_name */

undefined4 stimer_get_name(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return *(undefined4 *)(param_1 + 8);
}


