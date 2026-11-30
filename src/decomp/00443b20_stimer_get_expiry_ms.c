/* 00443b20 stimer_get_expiry_ms */

int stimer_get_expiry_ms(int param_1)

{
  if (param_1 == 0) {
    return 0;
  }
  return DAT_0048a584 * *(int_u *)(param_1 + 0x18);
}


