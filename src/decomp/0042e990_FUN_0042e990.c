/* 0042e990 atsha204a_data_zone_is_locked (was FUN_0042e990) */
undefined1 atsha204a_data_zone_is_locked(void) __asm__("FUN_0042e990");
undefined1 atsha204a_data_zone_is_locked(void)

{
  int lock_ret;
  undefined1 locked;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define zone_state (*( undefined1 (*)[12] )( __frame + 0 ))
  zone_state[0] = 0;
  lock_ret = atcab_is_locked(1,zone_state);
  locked = 0;
  if (lock_ret == 0) {
    locked = zone_state[0];
  }
  return locked;
}


