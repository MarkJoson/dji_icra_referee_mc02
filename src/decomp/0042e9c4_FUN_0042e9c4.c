/* 0042e9c4 atsha204a_read_enc_data (was FUN_0042e9c4) */
int atsha204a_read_enc_data(undefined4 slot_idx,undefined4 data_out,undefined4 block,undefined4 key) __asm__("FUN_0042e9c4");
int atsha204a_read_enc_data(undefined4 slot_idx,undefined4 data_out,undefined4 block,undefined4 key)

{
  int ret;
  
  ret = atsha204a_data_zone_is_locked();
  if (ret == 0) {
    ret = -1;
  }
  else {
    ret = atcab_read_encrypted(slot_idx,data_out,block,key);
    ret = -(uint)(ret != 0);
  }
  return ret;
}


