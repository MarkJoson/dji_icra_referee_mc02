/* 0043530c atcab_lock_data_zone */
/* Wave 2 A6: named the ATCA lock-mode constant used by this wrapper. */
#define k_atca_lock_mode_data 0x81 /* data-zone lock mode */

void atcab_lock_data_zone(void)

{
  atcab_lock(k_atca_lock_mode_data,0);
  return;
}


