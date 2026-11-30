/* 00443c3c stimer_start */

void stimer_start(undefined4 *param_1)

{
  if ((param_1 == (undefined4 *)0x0) || (*(char *)((int)param_1 + 0x11) != '\0')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_018978f4);
  if (*(char *)((int)param_1 + 0x11) == '\0') {
    *(undefined1 *)((int)param_1 + 0x11) = 1;
    *(undefined4 **)(PTR_LOOP_0048a590 + 4) = param_1;
    *param_1 = PTR_LOOP_0048a590;
    param_1[1] = &PTR_LOOP_0048a590;
    PTR_LOOP_0048a590 = (undefined *)param_1;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_018978f4);
  return;
}


