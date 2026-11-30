/* 004364ac atcab_read_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_read_config_zone(int config_out)

{
  undefined4 status;
  
  status = 0xe2;
  if (config_out != 0) {
    status = atcab_read_bytes_zone(0,0,0,config_out,0x58);
  }
  return status;
}


