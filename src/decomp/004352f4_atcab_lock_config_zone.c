/* 004352f4 atcab_lock_config_zone */

void atcab_lock_config_zone(void)

{
  atcab_lock(0x80,0);
  return;
}


