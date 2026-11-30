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


