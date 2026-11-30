/* 00434efc atcab_is_slot_locked */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_is_slot_locked(uint slot,byte *is_locked_out)

{
  int status;
  unsigned char __pad16[16]; unsigned char __frame[48];
#define lock_byte0 (*( undefined1 * )( __frame + 0 ))
#define lock_byte1 (*( undefined1 * )( __frame + 1 ))

  status = 0xe2;
  if (((slot & 0xff) < 0x10) && (is_locked_out != (byte *)0x0)) {
    status = atcab_read_data(0,0,2,6,&lock_byte0,4);
    if (status == 0) {
      *is_locked_out = (byte)((int)(uint)CONCAT11(lock_byte1,lock_byte0) >> (slot & 0x1f)) & 1 ^ 1;
    }
  }
  return status;
}


