/* 00436a04 atcab_hw_sha2_256_update */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_hw_sha2_256_update(int_u *ctx,void *data,uint length)

{
  uint aux_u32;
  int status;
  uint copy_len;
  
  aux_u32 = 0x40 - ctx[1];
  copy_len = length;
  if (aux_u32 < length) {
    copy_len = aux_u32;
  }
  memcpy((void *)((int)ctx + ctx[1] + 8),data,copy_len);
  if (length + ctx[1] < 0x40) {
    ctx[1] = length + ctx[1];
LAB_00436af4:
    status = 0;
  }
  else {
    status = atcab_sha_update(ctx + 2);
    if (status == 0) {
      aux_u32 = 0;
      do {
        if (aux_u32 == length - copy_len >> 6) {
          status = (aux_u32 + 1) * 0x40;
          aux_u32 = length - copy_len & 0x3f;
          *ctx = *ctx + status;
          ctx[1] = aux_u32;
          memcpy(ctx + 2,(void *)((int)data + status + -0x40 + copy_len),aux_u32);
          goto LAB_00436af4;
        }
        status = atcab_sha_update((int)data + aux_u32 * 0x40 + copy_len);
        aux_u32 = aux_u32 + 1;
      } while (status == 0);
    }
  }
  return status;
}


