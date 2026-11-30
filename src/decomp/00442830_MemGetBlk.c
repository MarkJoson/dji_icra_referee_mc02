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


