/* 00435138 atcab_write_data (was FUN_00435138) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
void atcab_write_data(uint zone) __asm__("FUN_00435138");
void atcab_write_data(uint zone)

{
  int status;
  undefined4 data_buf;
  char data_size;
  undefined2 *addr_ptr;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_words (*( undefined2 (*)[6] )( __frame + 0 ))
  addr_ptr = addr_words;
  status = atcab_get_addr();
  if (status == 0) {
    if (data_size == ' ') {
      zone = zone | 0x80;
    }
    atcab_write(zone,addr_words[0],data_buf,0,addr_ptr);
  }
  return;
}


