/* 0043530c atcab_lock_data_zone */

void atcab_lock_data_zone(void)

{
  atcab_lock(0x81,0);
  return;
}


