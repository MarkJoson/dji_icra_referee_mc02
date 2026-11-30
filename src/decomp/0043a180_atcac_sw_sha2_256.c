/* 0043a180 atcac_sw_sha2_256 */

undefined4 atcac_sw_sha2_256(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_d0 [192];
  
  sw_sha256_init(auStack_d0);
  sw_sha256_update(auStack_d0,param_1,param_2);
  sw_sha256_final(auStack_d0,param_3);
  return 0;
}


