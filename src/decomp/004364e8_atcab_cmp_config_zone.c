/* 004364e8 atcab_cmp_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_cmp_config_zone(int config_data,undefined1 *is_equal_out)

{
  int cmp_result;
  int status;
  undefined1 config_buf [16];
  undefined1 config_buf10 [112];
  
  if (config_data == 0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (is_equal_out != (undefined1 *)0x0) {
      *is_equal_out = 0;
      status = atcab_read_config_zone(config_buf);
      if ((status == 0) && (cmp_result = memcmp(config_buf10,(void *)(config_data + 0x10),0x24), cmp_result == 0)) {
        *is_equal_out = 1;
      }
    }
  }
  return status;
}


