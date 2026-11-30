/* 004349f4 atcab_verify_stored */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_verify_stored(int signature,int message,ushort key_id,int is_verified)

{
  int status;
  int verify_result;
  
  status = 0xe2;
  if ((((key_id < 0x10) && (message != 0)) && (signature != 0)) && (is_verified != 0)) {
    status = atcab_challenge();
    if (status == 0) {
      verify_result = atcab_verify(0,key_id,message,0,0);
      *(bool *)is_verified = verify_result == 0;
      if (verify_result != 0xd1) {
        status = verify_result;
      }
    }
    atidle();
  }
  return status;
}


