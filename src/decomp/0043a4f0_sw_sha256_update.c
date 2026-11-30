/* 0043a4f0 sw_sha256_update */
/* Renamed: param_1 -> ctx, param_2 -> data, param_3 -> len, uVar1 -> tmp_u32, __n -> copy_len, iVar2 -> block_bytes */

void sw_sha256_update(int_u *ctx,void *data,uint len)

{
  uint tmp_u32;
  uint copy_len;
  int block_bytes;
  
  tmp_u32 = 0x40 - ctx[1];
  copy_len = len;
  if (tmp_u32 < len) {
    copy_len = tmp_u32;
  }
  memcpy((void *)((int)ctx + ctx[1] + 8),data,copy_len);
  if (len + ctx[1] < 0x40) {
    ctx[1] = len + ctx[1];
    return;
  }
  tmp_u32 = len - copy_len >> 6;
  sw_sha256_transform(ctx,ctx + 2,1);
  sw_sha256_transform(ctx,(int)data + copy_len,tmp_u32);
  block_bytes = (tmp_u32 + 1) * 0x40;
  tmp_u32 = len - copy_len & 0x3f;
  *ctx = *ctx + block_bytes;
  ctx[1] = tmp_u32;
  memcpy(ctx + 2,(void *)((int)data + block_bytes + -0x40 + copy_len),tmp_u32);
  return;
}


