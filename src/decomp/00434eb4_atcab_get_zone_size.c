/* 00434eb4 atcab_get_zone_size */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_get_zone_size(char zone,undefined4 slot,undefined4 *zone_size_out)

{
  undefined4 zone_size;
  
  if (zone_size_out == (undefined4 *)0x0) {
    return 0xe2;
  }
  if (zone == '\x01') {
    zone_size = 0x40;
  }
  else {
    zone_size = 0x58;
    if (zone != '\0') {
      if (zone != '\x02') {
        return 0xe2;
      }
      zone_size = 0x20;
    }
  }
  *zone_size_out = zone_size;
  return 0;
}


