/* 00435324 atcab_lock_data_slot */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_lock_data_slot(uint slot)

{
  atcab_lock((slot & 0x3f) << 2 | 2,0);
  return;
}


