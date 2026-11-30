extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043da40 heap_malloc */
/* Rewritten from golden disassembly: Ghidra collapsed the free-list init. */

int heap_malloc(uint param_1)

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
  if (DAT_00492ec8 == 0) {
    DAT_00492ec8 = 1;
    pthread_mutex_init((pthread_mutex_t *)mem_mutex,(pthread_mutexattr_t *)0x0);
    { unsigned r; __asm__ volatile("lw %0,76($30)":"=r"(r)); { unsigned e2; __asm__ volatile("move %0,$31":"=r"(e2)); dbgv("hm_mtx",r); dbgv("hm_mtxr",e2);} }
  }
  pthread_mutex_lock((pthread_mutex_t *)mem_mutex);
  ret = 0;
  if (DAT_00492ebc == 0) {
    blk = (uint *)(((uint)&DAT_00492ed0 + 7u) & ~7u);
    next = (uint *)((((uint)blk + 0x1400000u - 8u) + 7u) & ~7u);
    heap_lo = (uint)blk; heap_hi = (uint)next;
    DAT_00492ec0 = (uint)blk;
    DAT_00492ec4 = 0;
    next[1] = 0;
    next[0] = 0;
    blk[1] = (uint)next - (uint)blk;
    blk[0] = (uint)next;
    DAT_00492eb4 = blk[1];
    DAT_00492eb8 = blk[1];
    DAT_00492ebc = (uint)next;
    DAT_00492eb0 = 0x80000000u;
  }
  if ((param_1 & DAT_00492eb0) == 0) {
    if (param_1 == 0) goto unlock;
    need = param_1 + 8;
    if ((need & 7) != 0) need = (need & ~7u) + 8;
    if (need == 0) goto unlock;
    if (need > DAT_00492eb8) goto unlock;
    slot = (uint *)&DAT_00492ec0;
    cur = (uint *)DAT_00492ec0;
    for (;;) {
      if (cur[1] < need) {
        next = (uint *)cur[0];
        if (next == 0) {
          if (cur != (uint *)DAT_00492ebc) break;
          goto unlock;
        }
        slot = cur;
        cur = next;
      }
      else {
        if (cur != (uint *)DAT_00492ebc) break;
        goto unlock;
      }
    }
    old_free = DAT_00492eb8;
    ret = (int)(cur + 2);
    *slot = cur[0];
    rest = cur[1] - need;
    if (rest >= 17) {
      blk = (uint *)((uint)cur + need);
      blk[1] = rest;
      cur[1] = need;
      FUN_0043d9a0(blk);
    }
    rest = old_free - cur[1];
    DAT_00492eb8 = rest;
    if (rest < DAT_00492eb4) DAT_00492eb4 = rest;
    cur[1] = cur[1] | DAT_00492eb0;
    cur[0] = 0;
  }
unlock:
  if (ret != 0 && (uint)ret - heap_lo >= heap_hi - heap_lo) if (!rm_quiet) dbgv("hm_oob",(unsigned)ret);
  pthread_mutex_unlock((pthread_mutex_t *)mem_mutex);
  { unsigned r; __asm__ volatile("lw %0,76($30)":"=r"(r)); dbgv("hm_slot",r); dbgv("hm_exp",exp_ra); }
  return ret;
}
