extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043da40 heap_malloc */
/* Renamed: param_1 -> size */
/* Rewritten from golden disassembly: Ghidra collapsed the free-list init. */

int heap_malloc(uint size)

{ unsigned exp_ra;
  uint need;
  uint rest;
  uint *slot;
  uint *cur;
  uint *next;
  uint *blk;
  int ret;
  uint old_free;
  static uint heap_lo, heap_hi;

  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (g_heap_mutex_inited == 0) {
    g_heap_mutex_inited = 1;
    pthread_mutex_init((pthread_mutex_t *)mem_mutex,(pthread_mutexattr_t *)0x0);
    { unsigned r; __asm__ volatile("lw %0,76($30)":"=r"(r)); { unsigned e2; __asm__ volatile("move %0,$31":"=r"(e2)); dbgv("hm_mtx",r); dbgv("hm_mtxr",e2);} }
  }
  pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
  ret = 0;
  if (p_heap_tail_blk == 0) {
    blk = (uint *)(((uint)&p_heap_first_blk_next + 7u) & ~7u);
    next = (uint *)((((uint)blk + 0x1400000u - 8u) + 7u) & ~7u);
    heap_lo = (uint)blk; heap_hi = (uint)next;
    p_heap_free_list = (uint)blk;
    g_heap_reserved_word = 0;
    next[1] = 0;
    next[0] = 0;
    blk[1] = (uint)next - (uint)blk;
    blk[0] = (uint)next;
    g_heap_min_free_ever = blk[1];
    g_heap_free_bytes = blk[1];
    p_heap_tail_blk = (uint)next;
    g_heap_used_flag = 0x80000000u;
  }
  if ((size & g_heap_used_flag) == 0) {
    if (size == 0) goto unlock;
    need = size + 8;
    if ((need & 7) != 0) need = (need & ~7u) + 8;
    if (need == 0) goto unlock;
    if (need > g_heap_free_bytes) goto unlock;
    slot = (uint *)&p_heap_free_list;
    cur = (uint *)p_heap_free_list;
    for (;;) {
      if (cur[1] < need) {
        next = (uint *)cur[0];
        if (next == 0) {
          if (cur != (uint *)p_heap_tail_blk) break;
          goto unlock;
        }
        slot = cur;
        cur = next;
      }
      else {
        if (cur != (uint *)p_heap_tail_blk) break;
        goto unlock;
      }
    }
    old_free = g_heap_free_bytes;
    ret = (int)(cur + 2);
    *slot = cur[0];
    rest = cur[1] - need;
    if (rest >= 17) {
      blk = (uint *)((uint)cur + need);
      blk[1] = rest;
      cur[1] = need;
      heap_insert_free_block(blk);
    }
    rest = old_free - cur[1];
    g_heap_free_bytes = rest;
    if (rest < g_heap_min_free_ever) g_heap_min_free_ever = rest;
    cur[1] = cur[1] | g_heap_used_flag;
    cur[0] = 0;
  }
unlock:
  if (ret != 0 && (uint)ret - heap_lo >= heap_hi - heap_lo) if (!rm_quiet) dbgv("hm_oob",(unsigned)ret);
  pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
  { unsigned r; __asm__ volatile("lw %0,76($30)":"=r"(r)); dbgv("hm_slot",r); dbgv("hm_exp",exp_ra); }
  return ret;
}
