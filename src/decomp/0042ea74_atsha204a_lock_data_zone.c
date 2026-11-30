/* 0042ea74 atsha204a_lock_data_zone */

byte atsha204a_lock_data_zone(void)

{
  int status;
  byte lock_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char * )( __frame + 0 ))
#define config_lock_resp (*( char (*)[11] )( __frame + 1 ))

  config_lock_resp[0] = '\0';
  data_lock_resp = '\0';
  status = atcab_is_locked(0,config_lock_resp);
  if ((status == 0) && (status = atcab_is_locked(1,&data_lock_resp), status == 0)) {
    lock_result = 1;
    if ((config_lock_resp[0] != '\0') && (lock_result = 2, data_lock_resp == '\0')) {
      status = atcab_lock_data_zone();
      lock_result = -(status != 0) & 3;
    }
  }
  else {
    lock_result = 3;
  }
  return lock_result;
}


