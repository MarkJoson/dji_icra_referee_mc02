/* 00431b08 enter_custom_area */

void enter_custom_area(void)

{
  bool bVar1;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_10 (*( int (*)[2] )( __frame + 0 ))
  local_10[0] = 0;
  get_dec_from_file("/etc/robomaster/config/country_code_watchdog",local_10);
  if (local_10[0] == 1) {
    set_country_code(0x188,1);
    set_country_code(0x188,0);
    switch_to_country_code(0x188);
  }
  bVar1 = local_10[0] != 0;
  local_10[0] = local_10[0] + -1;
  if (bVar1) {
    set_dec_to_file("/etc/robomaster/config/country_code_watchdog");
  }
  return;
}


