/* 0043494c atcab_verify_extern */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_verify_mode_external 2 /* external-public-key verify mode */

int atcab_verify_extern(int public_key,int message,int signature,int is_verified)

{
  int status;
  int verify_result;
  
  if (message == 0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (((public_key != 0) && (signature != 0)) && (is_verified != 0)) {
      status = atcab_challenge();
      if (status == 0) {
        verify_result = atcab_verify(k_atca_verify_mode_external,4,message,signature,0);
        *(bool *)is_verified = verify_result == 0;
        if (verify_result != 0xd1) {
          status = verify_result;
        }
      }
      atidle();
    }
  }
  return status;
}


