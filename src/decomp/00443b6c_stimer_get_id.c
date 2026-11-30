/* 00443b6c stimer_get_id */

#define k_stimer_id_off 0xc /* timer id field offset */

undefined4 stimer_get_id(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_id_off);
}


