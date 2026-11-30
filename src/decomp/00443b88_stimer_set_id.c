/* 00443b88 stimer_set_id */

#define k_stimer_id_off 0xc /* timer id field offset */

void stimer_set_id(int timer,undefined4 timer_id)

{
  if (timer != 0) {
    *(undefined4 *)(timer + k_stimer_id_off) = timer_id;
  }
  return;
}


