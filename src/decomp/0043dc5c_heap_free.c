extern void dbgv(const char*,unsigned);
/* 0043dc5c heap_free */
/* Rewritten from golden disassembly. */

void heap_free(int_u *param_1)

{
  uint f;

  if (param_1 == 0) return;
  f = *(uint *)((uchar *)param_1 - 4);
  if ((f & DAT_00492eb0) == 0) return;
  if (*(int_u *)((uchar *)param_1 - 8) != 0) return;
  *(uint *)((uchar *)param_1 - 4) = f & ~DAT_00492eb0;
  pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
  DAT_00492eb8 = DAT_00492eb8 + *(uint *)((uchar *)param_1 - 4);
  FUN_0043d9a0((undefined4 *)((uchar *)param_1 - 8));
  pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
  return;
}
