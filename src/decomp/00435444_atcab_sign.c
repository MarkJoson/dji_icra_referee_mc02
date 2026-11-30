/* 00435444 atcab_sign */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sign_mode_external 0x80 /* external-message sign mode */

void atcab_sign(undefined2 key_id,undefined4 message,undefined4 signature)

{
  int status;
  
  status = atcab_random(0);
  if ((status == 0) && (status = atcab_challenge(message), status == 0)) {
    atcab_sign_base(k_atca_sign_mode_external,key_id,signature);
    return;
  }
  return;
}


