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


