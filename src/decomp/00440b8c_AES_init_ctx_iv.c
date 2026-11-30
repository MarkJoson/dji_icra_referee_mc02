/* 00440b8c AES_init_ctx_iv */

#define k_aes_ctx_iv_off 0xb0 /* AES context IV offset in bytes */
#define k_aes_iv_size 0x10 /* AES IV length in bytes */

void AES_init_ctx_iv(int ctx,undefined4 key,void *iv)

{
  aes_key_expansion();
  memcpy((void *)(ctx + k_aes_ctx_iv_off),iv,k_aes_iv_size);
  return;
}


