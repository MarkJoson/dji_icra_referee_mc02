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


