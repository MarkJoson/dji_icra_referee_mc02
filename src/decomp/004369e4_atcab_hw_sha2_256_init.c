/* 004369e4 atcab_hw_sha2_256_init */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256_init(void *ctx)

{
  memset(ctx,0,0xa8);
  atcab_sha_start();
  return;
}


