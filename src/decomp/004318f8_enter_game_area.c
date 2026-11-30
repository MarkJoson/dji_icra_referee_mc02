/* 004318f8 enter_game_area */

void enter_game_area(void)

{
  int status;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define watchdog_cfg (*( undefined4 (*)[2] )( __frame + 0 ))
  watchdog_cfg[0] = 0;
  status = get_dec_from_file("/etc/robomaster/config/country_code_watchdog",watchdog_cfg);
  if (status != 0) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog",0);
    watchdog_cfg[0] = 0;
  }
  status = get_country_code();
  if (status != 0x184) {
    set_country_code(0x184,1);
    set_country_code(0x184,0);
    switch_to_country_code(0x184);
  }
  set_dec_to_file("/etc/robomaster/config/country_code_watchdog",4);
  return;
}


