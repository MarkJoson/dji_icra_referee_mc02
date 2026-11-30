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


