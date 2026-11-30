/* 00435324 atcab_lock_data_slot */

void atcab_lock_data_slot(uint param_1)

{
  atcab_lock((param_1 & 0x3f) << 2 | 2,0);
  return;
}


