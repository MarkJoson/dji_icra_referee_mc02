/* 00443cd0 stimer_stop */

void stimer_stop(int_u *param_1)

{
  int_u *piVar1;
  int iVar2;
  
  if ((param_1 == (int_u *)0x0) || (*(char *)((int)param_1 + 0x11) != '\x01')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_018978f4);
  if (*(char *)((int)param_1 + 0x11) == '\x01') {
    piVar1 = (int_u *)param_1[1];
    iVar2 = *param_1;
    *(undefined1 *)((int)param_1 + 0x11) = 0;
    *(int_u **)(iVar2 + 4) = piVar1;
    *piVar1 = iVar2;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_018978f4);
  return;
}


