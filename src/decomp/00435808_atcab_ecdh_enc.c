/* 00435808 atcab_ecdh_enc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_enc_pms_marker 0xffffffff /* marker word of an unset encrypted pre-master secret */

int atcab_ecdh_enc(short key_id,int pub_key,char *enc_pms,int pms)

{
  int status;
  int cmp_result;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define pms_marker (*( undefined4 (*)[2] )( __frame + 0 ))
  if (((pub_key == 0) || (enc_pms == (char *)0x0)) || (pms == 0)) {
    status = 0xe2;
  }
  else {
    status = atcab_ecdh(key_id);
    if (status == 0) {
      pms_marker[0] = k_atca_enc_pms_marker;
      cmp_result = memcmp(pms_marker,enc_pms + 0x12,4);
      if ((cmp_result == 0) && (*enc_pms == '\0')) {
        status = atcab_read_enc(key_id + 1,0,enc_pms,pms);
        return status;
      }
    }
  }
  return status;
}


