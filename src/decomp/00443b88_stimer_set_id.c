/* 00443b88 stimer_set_id */

void stimer_set_id(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0xc) = param_2;
  }
  return;
}


