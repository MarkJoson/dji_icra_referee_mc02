/* 00436c30 atcab_hw_sha2_256 */

void atcab_hw_sha2_256(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined1 auStack_b8 [168];
  
  iVar1 = atcab_hw_sha2_256_init(auStack_b8);
  if (iVar1 == 0) {
    iVar1 = atcab_hw_sha2_256_update(auStack_b8,param_1,param_2);
    if (iVar1 == 0) {
      atcab_hw_sha2_256_finish(auStack_b8,param_3);
    }
  }
  return;
}


