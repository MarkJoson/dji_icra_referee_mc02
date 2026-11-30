/* 0042eba0 atsha204a_read_slot */

void atsha204a_read_slot(undefined2 slot_id,undefined4 data_ptr)

{
  int status;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char (*)[12] )( __frame + 0 ))
  data_lock_resp[0] = '\0';
  status = atcab_is_locked(1,data_lock_resp);
  if ((status == 0) && (data_lock_resp[0] != '\0')) {
    atcab_read_bytes_zone(2,slot_id,0,data_ptr,0x20);
  }
  return;
}


