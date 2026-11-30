/* 00440bc8 AES_ctx_set_iv */

#define k_aes_ctx_iv_off 0xb0 /* AES context IV offset in bytes */
#define k_aes_iv_size 0x10 /* AES IV length in bytes */

void AES_ctx_set_iv(int ctx,void *iv)

{
  memcpy((void *)(ctx + k_aes_ctx_iv_off),iv,k_aes_iv_size);
  return;
}


