/* 00435b0c atcab_read_sig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_sig(uint key_id,void *signature)

{
  int status;
  undefined1 block_buf [36];
  
  key_id = key_id & 0xff;
  if (signature == (void *)0x0) {
    status = 0xe1;
  }
  else {
    status = 0xe1;
    if (key_id - 8 < 8) {
      status = atcab_read_data(2,key_id,0,0,block_buf,0x20);
      if (status == 0) {
        memcpy(signature,block_buf,0x20);
        status = atcab_read_data(2,key_id,1,0,block_buf,0x20);
        if (status == 0) {
          memcpy((void *)((int)signature + 0x20),block_buf,0x20);
        }
      }
    }
  }
  return status;
}


