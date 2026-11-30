/* 00436c94 atcab_sha */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_sha(undefined2 length,undefined4 data)

{
  atcab_hw_sha2_256(data,length);
  return;
}


