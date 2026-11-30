/* 00436c30 atcab_hw_sha2_256 */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256(undefined4 data,undefined4 length,undefined4 digest)

{
  int status;
  undefined1 ctx [168];
  
  status = atcab_hw_sha2_256_init(ctx);
  if (status == 0) {
    status = atcab_hw_sha2_256_update(ctx,data,length);
    if (status == 0) {
      atcab_hw_sha2_256_finish(ctx,digest);
    }
  }
  return;
}


