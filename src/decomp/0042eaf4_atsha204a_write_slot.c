/* 0042eaf4 atsha204a_write_slot */

byte atsha204a_write_slot(undefined2 slot_id,undefined4 slot_data)

{
  int status;
  byte write_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char * )( __frame + 0 ))
#define config_lock_resp (*( char (*)[11] )( __frame + 1 ))

  config_lock_resp[0] = '\0';
  data_lock_resp = '\0';
  status = atcab_is_locked(0,config_lock_resp);
  if ((status == 0) && (status = atcab_is_locked(1,&data_lock_resp), status == 0)) {
    write_result = 1;
    if ((config_lock_resp[0] != '\0') && (write_result = 2, data_lock_resp == '\0')) {
      status = atcab_write_zone(2,slot_id,0,0,slot_data,0x20);
      write_result = -(status != 0) & 3;
    }
  }
  else {
    write_result = 3;
  }
  return write_result;
}


