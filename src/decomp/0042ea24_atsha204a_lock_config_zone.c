/* 0042ea24 atsha204a_lock_config_zone */

int atsha204a_lock_config_zone(void)

{
  int status;
  int lock_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define lock_status_resp (*( char (*)[12] )( __frame + 0 ))
  lock_status_resp[0] = '\0';
  status = atcab_is_locked(0,lock_status_resp);
  lock_result = 2;
  if ((status == 0) && (lock_result = 1, lock_status_resp[0] == '\0')) {
    status = atcab_lock_config_zone();
    lock_result = (uint)(status != 0) << 1;
  }
  return lock_result;
}


