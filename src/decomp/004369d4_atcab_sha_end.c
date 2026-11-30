/* 004369d4 atcab_sha_end */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_sha_end(undefined4 digest,undefined2 length,undefined4 data)

{
  atcab_sha_base(2,length,data,digest);
  return;
}


