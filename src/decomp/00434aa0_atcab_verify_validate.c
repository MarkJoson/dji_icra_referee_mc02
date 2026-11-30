/* 00434aa0 atcab_verify_validate */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_verify_mode_validate 3 /* validate verify mode */

int atcab_verify_validate(ushort key_id,int message,int other_data,int is_verified)

{
  int status;
  
  status = 0xe2;
  if ((((key_id < 0x10) && (message != 0)) && (other_data != 0)) && (is_verified != 0)) {
    status = atcab_verify(k_atca_verify_mode_validate,key_id,message,0,other_data);
    *(bool *)is_verified = status == 0;
    if (status == 0xd1) {
      status = 0;
    }
  }
  return status;
}


