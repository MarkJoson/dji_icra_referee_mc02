/* 0043519c atcab_write_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4
atcab_write_zone(undefined1 zone,undefined2 slot,undefined1 block,undefined1 offset,
                int data,char data_size)

{
  undefined4 status;
  
  if ((data == 0) || ((data_size != '\x04' && (data_size != ' ')))) {
    return 0xe2;
  }
  status = atcab_write_data(zone,slot,block,offset);
  return status;
}


