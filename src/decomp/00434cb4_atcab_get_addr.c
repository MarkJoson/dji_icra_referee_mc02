/* 00434cb4 atcab_get_addr */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_get_addr(uint zone,short slot,uint block,ushort offset,ushort *addr_out)

{
  if ((addr_out == (ushort *)0x0) || ((zone & 3) == 3)) {
    return 0xe2;
  }
  *addr_out = 0;
  if ((zone & 3) == 2) {
    *addr_out = offset & 7 | slot << 3 | (ushort)((block & 0xff) << 8);
  }
  else {
    *addr_out = offset & 7 | (ushort)((block & 0xff) << 3);
  }
  return 0;
}


