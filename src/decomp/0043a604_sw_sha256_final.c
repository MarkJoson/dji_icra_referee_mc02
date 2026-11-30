/* 0043a604 sw_sha256_final */
/* Renamed: param_1 -> ctx, param_2 -> digest_out, iVar1 -> byte_idx, uVar2 -> bitlen_lo, uVar3 -> bitlen_total, uVar4 -> pad_len, iVar5 -> pos */

void sw_sha256_final(uint *ctx,int digest_out)

{
  int byte_idx;
  uint bitlen_lo;
  uint bitlen_total;
  uint pad_len;
  int pos;
  
  bitlen_lo = ctx[1];
  bitlen_total = bitlen_lo + *ctx;
  ctx[1] = bitlen_lo + 1;
  pad_len = -bitlen_lo - 9 & 0x3f;
  *ctx = bitlen_total;
  *(undefined1 *)((int)ctx + bitlen_lo + 8) = 0x80;
  memset((void *)((int)ctx + bitlen_lo + 9),0,pad_len + 4);
  pos = pad_len + ctx[1];
  *(char *)((int)ctx + pos + 0xc) = (char)((bitlen_total & 0x1fffffff) >> 0x15);
  *(char *)((int)ctx + pos + 0xd) = (char)((bitlen_total & 0x1fffffff) >> 0xd);
  *(char *)((int)ctx + pos + 0xe) = (char)((bitlen_total & 0x1fffffff) >> 5);
  ctx[1] = pos + 8U;
  *(char *)((int)ctx + pos + 0xf) = (char)bitlen_total * '\b';
  sw_sha256_transform(ctx,ctx + 2,pos + 8U >> 6);
  pos = 0;
  do {
    byte_idx = 3;
    do {
      *(char *)(digest_out + pos + byte_idx) = (char)ctx[0x22];
      byte_idx = byte_idx + -1;
      ctx[0x22] = ctx[0x22] >> 8;
    } while (byte_idx != -1);
    pos = pos + 4;
    ctx = ctx + 1;
  } while (pos != 0x20);
  return;
}


