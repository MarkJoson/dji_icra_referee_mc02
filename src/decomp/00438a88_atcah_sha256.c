/* 00438a88 atcah_sha256 */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcah_sha256(undefined4 length,undefined4 data)

{
  atcac_sw_sha2_256(data,length);
  return;
}


