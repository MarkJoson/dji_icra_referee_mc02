/* 00434f84 atcab_is_locked */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_is_locked(char zone,int is_locked_out)

{
  int status;
  undefined1 lock_buf [2];
  unsigned char __pad16[16]; unsigned char __frame[17];
#define lock_byte0 (*( char * )( __frame + 0 ))
#define lock_byte1 (*( char * )( __frame + 1 ))

  status = 0xe2;
  if ((is_locked_out != 0) && (status = atcab_read_data(0,0,2,5,lock_buf,4), status == 0)) {
    if (zone == '\0') {
      lock_byte0 = lock_byte1;
    }
    else if (zone != '\x01') {
      return 0xe2;
    }
    *(bool *)is_locked_out = lock_byte0 != 'U';
  }
  return status;
}


