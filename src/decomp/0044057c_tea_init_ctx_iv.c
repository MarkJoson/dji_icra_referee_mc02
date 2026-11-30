/* 0044057c tea_init_ctx_iv */

#define k_tea_key_size 0x10 /* TEA key length in bytes */
#define k_tea_iv_size 8 /* TEA CFB IV length in bytes */

void tea_init_ctx_iv(void *ctx,int key,int iv)

{
  undefined1 *p_key_prev;
  undefined1 *p_key_dst;
  undefined1 *p_key_dst_next;
  void *p_ctx;
  undefined1 *p_iv_dst;
  undefined1 *p_iv_src;
  undefined1 *p_key_src;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define iv_store (*( undefined1 (*)[16] )( __frame + 0 ))
#define key_store (*( undefined1 (*)[16] )( __frame + 16 ))

  /* Reverse key and IV bytes into host-endian storage at ctx[0..0x10) / ctx[0x10..0x18). */
  p_key_src = (undefined1 *)(key + 3);
  p_key_dst = key_store;
  p_iv_dst = iv_store;
  p_iv_src = (undefined1 *)(iv + 3);
  do {
    p_key_dst_next = p_key_dst + 4;
    *p_key_dst = *p_key_src;
    p_key_dst[1] = p_key_src[-1];
    p_key_dst[2] = p_key_src[-2];
    p_key_prev = p_key_src + -3;
    p_key_src = p_key_src + 4;
    p_key_dst[3] = *p_key_prev;
    *p_iv_dst = *p_iv_src;
    p_iv_dst[1] = p_iv_src[-1];
    p_iv_dst[2] = p_iv_src[-2];
    p_iv_dst[3] = p_iv_src[-3];
    p_key_dst = p_key_dst_next;
    p_iv_dst = p_iv_dst + 4;
    p_iv_src = p_iv_src + 4;
  } while (p_key_dst_next != key_store + k_tea_key_size);
  p_ctx = memcpy(ctx,key_store,k_tea_key_size);
  memcpy((void *)((int)p_ctx + k_tea_key_size),iv_store,k_tea_iv_size);
  return;
}


