/* 00436d74 atcab_write_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_config_zone(int config_data)

{
  int status;
  
  if (config_data == 0) {
    status = 0xe2;
  }
  else {
    status = atcab_write_bytes_zone(0,0,0x10,config_data + 0x10,0x48);
    if ((status == 0) && (status = atcab_updateextra(0,*(undefined1 *)(config_data + 0x54)), status == 0))
    {
      status = atcab_updateextra(1,*(undefined1 *)(config_data + 0x55));
      return status;
    }
  }
  return status;
}


