extern void dbgv(const char*,unsigned);
/* 0043dc5c heap_free */
/* Renamed: param_1 -> mem */
/* Rewritten from golden disassembly. */

void heap_free(int_u *mem)

{
  uint f;

  if (mem == 0) return;
  f = *(uint *)((uchar *)mem - 4);
  if ((f & g_heap_used_flag) == 0) return;
  if (*(int_u *)((uchar *)mem - 8) != 0) return;
  *(uint *)((uchar *)mem - 4) = f & ~g_heap_used_flag;
  pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
  g_heap_free_bytes = g_heap_free_bytes + *(uint *)((uchar *)mem - 4);
  heap_insert_free_block((undefined4 *)((uchar *)mem - 8));
  pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
  return;
}
