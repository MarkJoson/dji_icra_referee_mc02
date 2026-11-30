/* 0043f4e0 protocol_encrypt */
/* Renamed: param_1 -> dst, param_2 -> src, param_3 -> len, param_4 -> crypt_mode, uVar1 -> rc, auStack_d0 -> crypt_ctx */

undefined4 protocol_encrypt(void *dst,void *src,size_t len,uint crypt_mode)

{
  undefined4 rc;
  undefined1 crypt_ctx [192];
  
  if (g_protocol_encrypt_enabled == '\0') {
    memcpy(dst,src,len);
    rc = 0x19;
  }
  else if ((crypt_mode & 7) == 2) {
    tea_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
    tea_cfb_encrypt(crypt_ctx,dst,src,len);
    rc = 0;
  }
  else {
    rc = 0xd;
    if ((crypt_mode & 7) == 1) {
      AES_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
      AES_CTR_xcrypt_buffer(crypt_ctx,dst,src,len);
      rc = 0;
    }
  }
  return rc;
}


