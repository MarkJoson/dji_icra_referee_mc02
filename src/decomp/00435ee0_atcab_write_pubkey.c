/* 00435ee0 atcab_write_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_pubkey(uint slot,void *pubkey)

{
  int status;
  undefined1 block_data [4];
  undefined1 block_data4 [4];
  undefined1 block_data8 [24];
  
  slot = slot & 0xffff;
  if (pubkey == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (slot - 8 < 8) {
      memset(block_data,0,0x20);
      memcpy(block_data4,pubkey,0x1c);
      status = atcab_write_data(2,slot,0,0,block_data,0x20);
      if (status == 0) {
        memset(block_data,0,0x20);
        memcpy(block_data,(void *)((int)pubkey + 0x1c),4);
        memcpy(block_data8,(void *)((int)pubkey + 0x20),0x18);
        status = atcab_write_data(2,slot,1,0,block_data,0x20);
        if (status == 0) {
          memset(block_data,0,0x20);
          memcpy(block_data,(void *)((int)pubkey + 0x38),8);
          status = atcab_write_data(2,slot,2,0,block_data,0x20);
        }
      }
    }
  }
  return status;
}


