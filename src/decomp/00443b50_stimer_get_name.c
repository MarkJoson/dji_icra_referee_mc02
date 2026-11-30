/* 00443b50 stimer_get_name */

#define k_stimer_name_off 8 /* timer name pointer offset */

undefined4 stimer_get_name(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_name_off);
}


