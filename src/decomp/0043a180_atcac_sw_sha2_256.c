/* 0043a180 atcac_sw_sha2_256 */
/* Renamed: param_1 -> data, param_2 -> datalen, param_3 -> digest_out, auStack_d0 -> sha256_ctx */

undefined4 atcac_sw_sha2_256(undefined4 data,undefined4 datalen,undefined4 digest_out)

{
  undefined1 sha256_ctx [192];
  
  sw_sha256_init(sha256_ctx);
  sw_sha256_update(sha256_ctx,data,datalen);
  sw_sha256_final(sha256_ctx,digest_out);
  return 0;
}


