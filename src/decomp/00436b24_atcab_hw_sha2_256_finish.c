/* 00436b24 atcab_hw_sha2_256_finish */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256_finish(uint *ctx,undefined4 digest)

{
  uint block_len;
  uint bit_count;
  uint pad_len;
  int aux_i32;
  
  block_len = ctx[1];
  bit_count = block_len + *ctx;
  ctx[1] = block_len + 1;
  pad_len = -block_len - 9 & 0x3f;
  *ctx = bit_count;
  *(undefined1 *)((int)ctx + block_len + 8) = 0x80;
  memset((void *)((int)ctx + block_len + 9),0,pad_len + 4);
  aux_i32 = pad_len + ctx[1];
  *(char *)((int)ctx + aux_i32 + 0xc) = (char)((bit_count & 0x1fffffff) >> 0x15);
  *(char *)((int)ctx + aux_i32 + 0xd) = (char)((bit_count & 0x1fffffff) >> 0xd);
  *(char *)((int)ctx + aux_i32 + 0xe) = (char)((bit_count & 0x1fffffff) >> 5);
  ctx[1] = aux_i32 + 8;
  *(char *)((int)ctx + aux_i32 + 0xf) = (char)bit_count * '\b';
  aux_i32 = atcab_sha_base(1,0x40,ctx + 2,digest);
  if ((aux_i32 == 0) && (0x40 < ctx[1])) {
    atcab_sha_base(1,0x40,ctx + 0x12,digest);
    return;
  }
  return;
}


