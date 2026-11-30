/* 004352f4 atcab_lock_config_zone */
/* Wave 2 A6: named the ATCA lock-mode constant used by this wrapper. */
#define k_atca_lock_mode_config 0x80 /* configuration-zone lock mode */

void atcab_lock_config_zone(void)

{
  atcab_lock(k_atca_lock_mode_config,0);
  return;
}


