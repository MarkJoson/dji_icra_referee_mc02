/* 00431b08 enter_custom_area */

void enter_custom_area(void)

{
  bool has_count;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define watchdog_cfg (*( int (*)[2] )( __frame + 0 ))
  watchdog_cfg[0] = 0;
  get_dec_from_file("/etc/robomaster/config/country_code_watchdog",watchdog_cfg);
  if (watchdog_cfg[0] == 1) {
    set_country_code(0x188,1);
    set_country_code(0x188,0);
    switch_to_country_code(0x188);
  }
  has_count = watchdog_cfg[0] != 0;
  watchdog_cfg[0] = watchdog_cfg[0] + -1;
  if (has_count) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog");
  }
  return;
}


