/* 0043a708 sw_sha256 */

void sw_sha256(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 auStack_b8 [168];
  
  sw_sha256_init(auStack_b8);
  sw_sha256_update(auStack_b8,param_1,param_2);
  sw_sha256_final(auStack_b8,param_3);
  return;
}


