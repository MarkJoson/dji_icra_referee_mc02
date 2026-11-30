/* Cluster: heap_mem
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0043d9a0_FUN_0043d9a0 BYTES=776 SHA256=5c3422b5111ec1a86aeda1fdbcf789baf37d0bd14a242b749edb560b031e5e8c ===== */
/* 0043d9a0 heap_insert_free_block (was FUN_0043d9a0) */
/* Renamed: param_1 -> free_blk, puVar1 -> prev, puVar2 -> next */
void heap_insert_free_block(undefined4 *free_blk) __asm__("FUN_0043d9a0");
void heap_insert_free_block(undefined4 *free_blk)

{
  undefined4 *prev;
  undefined4 *next;
  
  prev = &p_heap_free_list;
  while (next = (undefined4 *)*prev, next < free_blk) {
    prev = next;
  }
  if ((undefined4 *)((int)prev + prev[1]) == free_blk) {
    prev[1] = free_blk[1] + prev[1];
    free_blk = prev;
  }
  if (((undefined4 *)((int)free_blk + free_blk[1]) == next) && (next != p_heap_tail_blk)) {
    free_blk[1] = next[1] + free_blk[1];
    next = *(undefined4 **)*prev;
  }
  *free_blk = next;
  if (prev != free_blk) {
    *prev = free_blk;
  }
  return;
}



/* ===== UNIT END 0043d9a0_FUN_0043d9a0 ===== */
/* ===== UNIT BEGIN 0043da40_heap_malloc BYTES=2664 SHA256=e9f66bd8400825ed1362fa389be0b0dd22b5d68b1411f064260578040705631f ===== */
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

/* ===== UNIT END 0043da40_heap_malloc ===== */
/* ===== UNIT BEGIN 0043dc5c_heap_free BYTES=633 SHA256=d9680683908b913f77b27a40a8598b8409f9357cb93d4c6bacd4399d9d046ebf ===== */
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

/* ===== UNIT END 0043dc5c_heap_free ===== */
/* ===== UNIT BEGIN 0043dd00_heap_get_free BYTES=96 SHA256=5371d29b027b794cdacf443167fc3f4128be87aec4569027f58990eaf4f322a8 ===== */
/* 0043dd00 heap_get_free */

undefined4 heap_get_free(void)

{
  return g_heap_free_bytes;
}



/* ===== UNIT END 0043dd00_heap_get_free ===== */
/* ===== UNIT BEGIN 0043dd10_heap_get_ever_free BYTES=109 SHA256=8cfd0414208323c551341a2099f2f9410fd9e163c8da9e142d87ba582c1a1595 ===== */
/* 0043dd10 heap_get_ever_free */

undefined4 heap_get_ever_free(void)

{
  return g_heap_min_free_ever;
}



/* ===== UNIT END 0043dd10_heap_get_ever_free ===== */
/* ===== UNIT BEGIN 00441fc0_fix_system BYTES=1191 SHA256=8d46841a9824997de2d98e294147e6599deffd099ede8ebcab99dd67ad5d1f4b ===== */
/* 00441fc0 fix_system */

undefined4 fix_system(char *cmd)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int rc;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (getenv("RM_FAST")) { unsigned r; system(cmd); __asm__ volatile("lw %0,60($30)":"=r"(r)); dbgv("fx_fast",r); dbgv("fx_fe",exp_ra); return 0; }
  /* Serialize system(cmd) behind g_fix_system_mutex. */
  if (g_fix_system_mutex_inited == '\0') {
    rc = pthread_mutex_init((pthread_mutex_t *)&g_fix_system_mutex,(pthread_mutexattr_t *)0x0);
    if (rc != 0) {
      return 0xffffffff;
    }
    g_fix_system_mutex_inited = '\x01';
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_fix_system_mutex); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_lk",r); }
  system(cmd); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_sys",r); dbgv("fx_exp",exp_ra);} }
  pthread_mutex_unlock((pthread_mutex_t *)&g_fix_system_mutex); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_un",r); }
  { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_ret",r); dbgv("fx_e0",exp_ra);} } return 0;
}



/* ===== UNIT END 00441fc0_fix_system ===== */
/* ===== UNIT BEGIN 004421a0_file_fread BYTES=695 SHA256=8b46dbbb6260202c2166ced715249b010ec22f223ed5b5ef194006e2a1cbce1f ===== */
/* 004421a0 file_fread */

#define k_file_io_err 0xffffffff /* -1: open/seek/read/write failure */
#define k_file_rec_size 4 /* 4-byte record granularity */

size_t file_fread(char *path,void *buf,size_t count,int offset)

{
  FILE *fp;
  size_t nread;
  int seek_rc;
  
  /* Open, seek to the requested record index, transfer, and close. */
  fp = fopen(path,"r");
  if (fp == (FILE *)0x0) {
    printf("fopen %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_rc = fseek(fp,offset << 2,0);
    if (seek_rc < 0) {
      fclose(fp);
      nread = k_file_io_err;
    }
    else {
      nread = fread(buf,k_file_rec_size,count,fp);
      fclose(fp);
    }
  }
  return nread;
}



/* ===== UNIT END 004421a0_file_fread ===== */
/* ===== UNIT BEGIN 00442260_file_fwrite BYTES=699 SHA256=751b7de941e85e525f85a9ec5751ab5416eaf532454c53170a9e794b017bdeea ===== */
/* 00442260 file_fwrite */

#define k_file_io_err 0xffffffff /* -1: open/seek/read/write failure */
#define k_file_rec_size 4 /* 4-byte record granularity */

size_t file_fwrite(char *path,void *buf,size_t count,int offset)

{
  FILE *fp;
  size_t nread;
  int seek_rc;
  
  /* Open, seek to the requested record index, transfer, and close. */
  fp = fopen(path,"a+");
  if (fp == (FILE *)0x0) {
    printf("fopen %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_rc = fseek(fp,offset << 2,0);
    if (seek_rc < 0) {
      fclose(fp);
      nread = k_file_io_err;
    }
    else {
      nread = fwrite(buf,k_file_rec_size,count,fp);
      fclose(fp);
    }
  }
  return nread;
}



/* ===== UNIT END 00442260_file_fwrite ===== */
/* ===== UNIT BEGIN 00442320_file_read BYTES=590 SHA256=a15bf86beed3c2c412d7aabcce708fafa8e47354d27ec2192ab3de2d4e86a9c7 ===== */
/* 00442320 file_read */

#define k_file_io_err (-1) /* -1: open/seek/read/write failure */

ssize_t file_read(char *path,void *buf,size_t count,__off_t offset)

{
  int fd;
  ssize_t nread;
  __off_t seek_off;
  
  /* Open, seek to the byte offset, transfer, and close. */
  fd = open(path,0);
  if (fd < 0) {
    printf("open %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_off = lseek(fd,offset,0);
    if (seek_off < 0) {
      close(fd);
      nread = k_file_io_err;
    }
    else {
      nread = read(fd,buf,count);
      close(fd);
    }
  }
  return nread;
}



/* ===== UNIT END 00442320_file_read ===== */
/* ===== UNIT BEGIN 004423d8_file_write BYTES=668 SHA256=b1d47a4f275fdfe68e45d5db169670655f08549000e0cb47b9854a2c315d32d2 ===== */
/* 004423d8 file_write */

#define k_file_io_err (-1) /* -1: open/seek/read/write failure */
#define k_open_write_create 0x101 /* O_WRONLY|O_CREAT */

ssize_t file_write(char *path,void *buf,size_t count,__off_t offset)

{
  int fd;
  ssize_t nread;
  __off_t seek_off;
  
  /* Open, seek to the byte offset, transfer, and close. */
  fd = open(path,k_open_write_create);
  if (fd < 0) {
    printf("open %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_off = lseek(fd,offset,0);
    if (seek_off < 0) {
      close(fd);
      nread = k_file_io_err;
    }
    else {
      nread = write(fd,buf,count);
      close(fd);
    }
  }
  return nread;
}



/* ===== UNIT END 004423d8_file_write ===== */
/* ===== UNIT BEGIN 004427a0_MemAddBlksToPool BYTES=665 SHA256=e614bc6145ea19c581ee7b8549e11ca6d3f02f1e621e767d2bbae6b37be78294 ===== */
/* 004427a0 MemAddBlksToPool */

void MemAddBlksToPool(int_u *pool,int_u *blocks,int count)

{
  bool more;
  int idx;
  int_u *p_next_block;
  int old_head;
  
  /* Thread the block array onto the pool free list (each block stores the next pointer). */
  if (blocks != (int_u *)0x0) {
    old_head = *pool;
    *(short_u *)(pool + 1) = (short)count + *(short_u *)(pool + 1);
    *pool = (int)blocks;
    idx = 0;
    while (more = idx < count + -1, idx = idx + 1, more) {
      p_next_block = (int_u *)((int)blocks + (uint)*(ushort *)((int)pool + 6));
      *blocks = (int)p_next_block;
      blocks = p_next_block;
    }
    *blocks = old_head;
  }
  return;
}



/* ===== UNIT END 004427a0_MemAddBlksToPool ===== */
/* ===== UNIT BEGIN 004427f4_MemPoolInit BYTES=513 SHA256=e92f855ebd4aa07b4a04d43d02bdbc8331b4eb40cbaf1072c85e246611a459bb ===== */
/* 004427f4 MemPoolInit */

void MemPoolInit(undefined4 *pool,int_u *blocks,int count,int block_size)

{
  int idx;
  
  /* Initialize a fixed-stride block pool from a caller-supplied block array. */
  *(short_u *)(pool + 1) = (short)count;
  *(short_u *)((int)pool + 6) = (short)block_size;
  *pool = blocks;
  if (blocks != (int_u *)0x0) {
    for (idx = 0; idx < count + -1; idx = idx + 1) {
      *blocks = (int)blocks + block_size;
      blocks = (int_u *)((int)blocks + block_size);
    }
  }
  return;
}



/* ===== UNIT END 004427f4_MemPoolInit ===== */
/* ===== UNIT BEGIN 00442830_MemGetBlk BYTES=417 SHA256=f9bc653503eea622d37497458bb828ae2d436d4ac149ea0f0b04a0bf91d5ad4f ===== */
/* 00442830 MemGetBlk */

undefined4 * MemGetBlk(undefined4 *pool)

{
  undefined4 *p_block;
  undefined4 next_block;
  
  /* Pop one block from the free list; returns NULL when empty. */
  if (*(short_u *)(pool + 1) == 0) {
    return (undefined4 *)0x0;
  }
  p_block = (undefined4 *)*pool;
  next_block = *p_block;
  *(short_u *)(pool + 1) = *(short_u *)(pool + 1) + -1;
  *pool = next_block;
  return p_block;
}



/* ===== UNIT END 00442830_MemGetBlk ===== */
/* ===== UNIT BEGIN 00442860_MemPutBlk BYTES=374 SHA256=cc8c7598575c977e9e4b67663d8d1bf2d11206ca46092660e035acc218119423 ===== */
/* 00442860 MemPutBlk */

#define k_mempool_err_null 0xffffffff /* -1: null block */

undefined4 MemPutBlk(undefined4 *pool,undefined4 *block)

{
  /* Push a block back onto the pool free list. */
  if (block == (undefined4 *)0x0) {
    return k_mempool_err_null;
  }
  *block = *pool;
  *pool = block;
  *(short_u *)(pool + 1) = *(short_u *)(pool + 1) + 1;
  return 0;
}



/* ===== UNIT END 00442860_MemPutBlk ===== */
