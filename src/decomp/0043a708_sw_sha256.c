/* 0043a708 sw_sha256 */
/* Renamed: param_1 -> data, param_2 -> datalen, param_3 -> digest_out, auStack_b8 -> sha256_ctx */

void sw_sha256(undefined4 data,undefined4 datalen,undefined4 digest_out)

{
  undefined1 sha256_ctx [168];
  
  sw_sha256_init(sha256_ctx);
  sw_sha256_update(sha256_ctx,data,datalen);
  sw_sha256_final(sha256_ctx,digest_out);
  return;
}


