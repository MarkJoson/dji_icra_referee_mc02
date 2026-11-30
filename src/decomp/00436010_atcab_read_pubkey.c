/* 00436010 atcab_read_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_pubkey(uint slot,void *pubkey)

{
  int status;
  undefined1 block_buf [4];
  undefined1 block_buf4 [4];
  undefined1 block_buf8 [28];
  
  slot = slot & 0xffff;
  if (pubkey == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (slot - 8 < 8) {
      status = atcab_read_data(2,slot,0,0,block_buf,0x20);
      if (status == 0) {
        memcpy(pubkey,block_buf4,0x1c);
        status = atcab_read_data(2,slot,1,0,block_buf,0x20);
        if (status == 0) {
          memcpy((void *)((int)pubkey + 0x1c),block_buf,4);
          memcpy((void *)((int)pubkey + 0x20),block_buf8,0x18);
          status = atcab_read_data(2,slot,2,0,block_buf,0x20);
          if (status == 0) {
            memcpy((void *)((int)pubkey + 0x38),block_buf,8);
          }
        }
      }
    }
  }
  return status;
}


