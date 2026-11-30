/* 004318f8 enter_game_area */

void enter_game_area(void)

{
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( undefined4 (*)[2] )( __frame + 0 ))
  local_10[0] = 0;
  iVar1 = get_dec_from_file("/etc/robomaster/config/country_code_watchdog",local_10);
  if (iVar1 != 0) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog",0);
    local_10[0] = 0;
  }
  iVar1 = get_country_code();
  if (iVar1 != 0x184) {
    set_country_code(0x184,1);
    set_country_code(0x184,0);
    switch_to_country_code(0x184);
  }
  set_dec_to_file("/etc/robomaster/config/country_code_watchdog",4);
  return;
}


