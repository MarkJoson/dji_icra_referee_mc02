/* Cluster: atcab
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00434068_FUN_00434068 BYTES=1858 SHA256=e784d21daf7f7a5c1321700b7cdedb677fbf60c3554c5e80c4b67ee6861c3e0d ===== */
/* 00434068 atcab_sha_send_cmd (was FUN_00434068) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
int atcab_sha_send_cmd(undefined1 sha_mode,size_t data_len,void *data,void *digest) __asm__("FUN_00434068");
int atcab_sha_send_cmd(undefined1 sha_mode,size_t data_len,void *data,void *digest)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  int ret_status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  cmd_param1 = (undefined2)data_len;
  cmd_mode = sha_mode;
  memcpy(&rsp_packet,data,data_len);
  status = atSHA(&cmd_packet);
  ret_status = status;
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x10);
    wake_status = atwake();
    if ((wake_status == 0) && (ret_status = atsend(&cmd_packet,cmd_count), ret_status == 0)) {
      atca_delay_ms(exec_time_ms);
      ret_status = atreceive(&rsp_packet,rsp_size);
      if (ret_status == 0) {
        if (rsp_size < 4) {
          ret_status = 0xe7;
          if (rsp_size == 0) goto LAB_00434160;
        }
        else {
          ret_status = isATCAError(&rsp_packet);
          if ((ret_status != 0) || (ret_status = status, rsp_size == 4)) goto LAB_00434160;
          if (rsp_size == 0x23) {
            if (digest != (void *)0x0) {
              memcpy(digest,rsp_data,0x20);
            }
            goto LAB_00434160;
          }
        }
        ret_status = 0xe6;
      }
    }
  }
LAB_00434160:
  atidle();
  return ret_status;
}



/* ===== UNIT END 00434068_FUN_00434068 ===== */
/* ===== UNIT BEGIN 00434184_atcab_version BYTES=214 SHA256=a79fc76d434515b9e7d70ec4a615c5550c0d4bab708b42c8d045cf379c0d9fa0 ===== */
/* 00434184 atcab_version */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_version(char *version_str)

{
  strcpy(version_str,atca_version);
  return 0;
}



/* ===== UNIT END 00434184_atcab_version ===== */
/* ===== UNIT BEGIN 004341a8_atcab_release BYTES=80 SHA256=885c8169427e942067a4a07aa4964bfbfae660e7d59709eb6a9bc06458c8c716 ===== */
/* 004341a8 atcab_release */

undefined4 atcab_release(void)

{
  return 0;
}



/* ===== UNIT END 004341a8_atcab_release ===== */
/* ===== UNIT BEGIN 004341c8_atcab_info BYTES=1413 SHA256=8c3664f314fd071e409687865de4240ebf0489dad7d297e605daed081b2ccfd5 ===== */
/* 004341c8 atcab_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_info(void *info_buf)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  cmd_mode = 0;
  cmd_param1 = 0;
  if (info_buf == (void *)0x0) {
    status = 0xe2;
    goto LAB_00434298;
  }
  status = atInfo(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(8);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
          goto LAB_00434298;
        }
        status = isATCAError(&rsp_packet);
        if (status == 0) {
          memcpy(info_buf,rsp_data,4);
          goto LAB_00434298;
        }
      }
    }
  }
  if (status == 0xf0) {
    return 0xf0;
  }
LAB_00434298:
  atidle();
  return status;
}



/* ===== UNIT END 004341c8_atcab_info ===== */
/* ===== UNIT BEGIN 004342cc_atcab_random BYTES=1495 SHA256=effb06451682e2a1d9c4b9622ba7a76647347b034a178eb25288c795ba1d1aef ===== */
/* 004342cc atcab_random */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_random(void *rand_out)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_packet (*( byte * )( __frame + 5 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  cmd_mode = 0;
  cmd_param1 = 0;
  status = atRandom(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0xe);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = 0xe7;
          if (rsp_size == 0) goto LAB_004343ac;
        }
        else {
          status = isATCAError(&rsp_packet);
          if (status != 0) goto LAB_004343ac;
          if ((rsp_packet <= rsp_size) && (rsp_packet == 0x23)) {
            if (rand_out != (void *)0x0) {
              memcpy(rand_out,rsp_data,0x20);
            }
            goto LAB_004343ac;
          }
        }
        status = 0xe6;
      }
    }
  }
LAB_004343ac:
  atidle();
  return status;
}



/* ===== UNIT END 004342cc_atcab_random ===== */
/* ===== UNIT BEGIN 004343d0_atcab_genkey_base BYTES=1566 SHA256=ffabc040f87030b085994b5c194b10516594bd5a8609279023fc50bfef9b2955 ===== */
/* 004343d0 atcab_genkey_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_genkey_base(undefined1 genkey_mode,undefined2 key_id,byte *other_data,void *pubkey_out)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define pkt_data0 (*( byte * )( __frame + 5 ))
#define pkt_data1 (*( byte * )( __frame + 6 ))
#define pkt_data2 (*( byte * )( __frame + 7 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  if (other_data != (byte *)0x0) {
    pkt_data0 = *other_data;
    pkt_data1 = other_data[1];
    pkt_data2 = other_data[2];
  }
  cmd_mode = genkey_mode;
  cmd_param1 = key_id;
  status = atGenKey(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(6);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&pkt_data0,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(&pkt_data0);
          if (((status == 0) && (pubkey_out != (void *)0x0)) && (4 < pkt_data0)) {
            memcpy(pubkey_out,&pkt_data1,pkt_data0 - 3);
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 004343d0_atcab_genkey_base ===== */
/* ===== UNIT BEGIN 004344ec_atcab_genkey BYTES=355 SHA256=31da36beff604ebfb3d1c9f67b8e05614477c23dfaf443f2411b5412c501fc0a ===== */
/* 004344ec atcab_genkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_genkey_mode_public 4 /* public-key generation mode passed to atcab_genkey_base */

void atcab_genkey(undefined2 key_id,undefined4 pubkey_out)

{
  atcab_genkey_base(k_atca_genkey_mode_public,key_id,0,pubkey_out);
  return;
}



/* ===== UNIT END 004344ec_atcab_genkey ===== */
/* ===== UNIT BEGIN 00434500_atcab_challenge BYTES=1260 SHA256=013328be5d6323049e8abb3978a408e90425d71e1f3811b7e869e6da7f7c5ce0 ===== */
/* 00434500 atcab_challenge */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_challenge(void *challenge)

{
  undefined4 exec_time_ms;
  int status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 (*)[132] )( __frame + 5 ))

  status = 0xe2;
  if (challenge != (void *)0x0) {
    cmd_mode = 3;
    cmd_param1 = 0;
    memcpy(rsp_packet,challenge,0x20);
    status = atNonce(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(0xb);
      status = atwake();
      if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(rsp_packet,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(rsp_packet);
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00434500_atcab_challenge ===== */
/* ===== UNIT BEGIN 004345dc_atcab_challenge_seed_update BYTES=1560 SHA256=833582ed6c8a6f43e6472516d07fb48efa365bc37b3497c58e65446741d3eb1f ===== */
/* 004345dc atcab_challenge_seed_update */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_challenge_seed_update(void *seed,void *seed_digest)

{
  undefined4 exec_time_ms;
  int status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  if (seed == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (seed_digest != (void *)0x0) {
      cmd_mode = 0;
      cmd_param1 = 0;
      memcpy(&rsp_packet,seed,0x14);
      status = atNonce(&cmd_packet);
      if (status == 0) {
        exec_time_ms = atGetExecTime(0xb);
        status = atwake();
        if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
          atca_delay_ms(exec_time_ms);
          status = atreceive(&rsp_packet,rsp_size);
          if (status == 0) {
            if (rsp_size < 4) {
              status = (rsp_size == 0) + 0xe6;
            }
            else {
              status = isATCAError(&rsp_packet);
              if (status == 0) {
                memcpy(seed_digest,rsp_data,0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 004345dc_atcab_challenge_seed_update ===== */
/* ===== UNIT BEGIN 004346ec_atcab_nonce_base BYTES=1508 SHA256=35e6a102549445719c8400a0329451d7df47b3bcfeb627cd0e6fd7308a934a33 ===== */
/* 004346ec atcab_nonce_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_nonce_base(char nonce_mode,void *nonce_in,void *nonce_out)

{
  int status;
  undefined4 exec_time_ms;
  size_t copy_len;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  cmd_param1 = 0;
  if (nonce_mode == '\x03') {
    copy_len = 0x20;
  }
  else {
    copy_len = 0x14;
  }
  cmd_mode = nonce_mode;
  memcpy(&rsp_packet,nonce_in,copy_len);
  status = atNonce(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0xb);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(&rsp_packet);
          if (((status == 0) && (nonce_out != (void *)0x0)) && (0x22 < rsp_size)) {
            memcpy(nonce_out,rsp_data,0x20);
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 004346ec_atcab_nonce_base ===== */
/* ===== UNIT BEGIN 00434808_atcab_verify BYTES=1800 SHA256=8fea57be5cefeecafa7b551a6d591fa256f4ae9c65a63c4cebcbc075e53cea8d ===== */
/* 00434808 atcab_verify */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_verify(char verify_mode,undefined2 key_id,void *message,void *signature,void *other_data)

{
  void *signature_ptr;
  int status;
  undefined4 exec_time_ms;
  size_t copy_len;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define message_buf (*( undefined1 (*)[64] )( __frame + 5 ))
#define signature_buf (*( undefined1 (*)[68] )( __frame + 69 ))

  if (message == (void *)0x0) {
    return 0xe2;
  }
  signature_ptr = signature;
  if (((verify_mode == '\x02') || (signature_ptr = other_data, verify_mode == '\x03')) && (signature_ptr == (void *)0x0)) {
    return 0xe2;
  }
  cmd_mode = verify_mode;
  cmd_param1 = key_id;
  memcpy(message_buf,message,0x40);
  if (verify_mode == '\x02') {
    copy_len = 0x40;
  }
  else {
    if (other_data == (void *)0x0) goto LAB_004348a0;
    copy_len = 0x13;
    signature = other_data;
  }
  memcpy(signature_buf,signature,copy_len);
LAB_004348a0:
  status = atVerify(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x13);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(message_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(message_buf);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00434808_atcab_verify ===== */
/* ===== UNIT BEGIN 0043494c_atcab_verify_extern BYTES=811 SHA256=248b8929ffb072f88c436d169b0fba248bb93ae9d1c712fcaf54b029ec8c605d ===== */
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
      status = atcab_challenge(public_key);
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



/* ===== UNIT END 0043494c_atcab_verify_extern ===== */
/* ===== UNIT BEGIN 004349f4_atcab_verify_stored BYTES=640 SHA256=0029f26b1c004a5b1d8ef64e3f54a359c5677c77383862dbe579e3de42055161 ===== */
/* 004349f4 atcab_verify_stored */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_verify_stored(int signature,int message,ushort key_id,int is_verified)

{
  int status;
  int verify_result;
  
  status = 0xe2;
  if ((((key_id < 0x10) && (message != 0)) && (signature != 0)) && (is_verified != 0)) {
    status = atcab_challenge(signature);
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



/* ===== UNIT END 004349f4_atcab_verify_stored ===== */
/* ===== UNIT BEGIN 00434aa0_atcab_verify_validate BYTES=598 SHA256=c705e6c9fb042c73905bba6dbb369f96e325f03f52c90167aac76529fa847a00 ===== */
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



/* ===== UNIT END 00434aa0_atcab_verify_validate ===== */
/* ===== UNIT BEGIN 00434b18_atcab_verify_invalidate BYTES=608 SHA256=3c12635e5ff605a0bb3d2ffe6346a7bb693926f14e312962b128d168a42d061e ===== */
/* 00434b18 atcab_verify_invalidate */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_verify_mode_invalidate 7 /* invalidate verify mode */

int atcab_verify_invalidate(ushort key_id,int message,int other_data,int is_verified)

{
  int status;
  
  status = 0xe2;
  if ((((key_id < 0x10) && (message != 0)) && (other_data != 0)) && (is_verified != 0)) {
    status = atcab_verify(k_atca_verify_mode_invalidate,key_id,message,0,other_data);
    *(bool *)is_verified = status == 0;
    if (status == 0xd1) {
      status = 0;
    }
  }
  return status;
}



/* ===== UNIT END 00434b18_atcab_verify_invalidate ===== */
/* ===== UNIT BEGIN 00434b90_atcab_ecdh BYTES=1597 SHA256=8a2cd39d603fb652b9c2e0c41660a2343d44f23dbb3f50b18ff315fae2aac60e ===== */
/* 00434b90 atcab_ecdh */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_ecdh(undefined2 key_id,void *pub_key,void *shared_secret)

{
  undefined4 exec_time_ms;
  int status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  if (pub_key == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (shared_secret != (void *)0x0) {
      memset(shared_secret,0,0x20);
      cmd_mode = 0;
      cmd_param1 = key_id;
      memcpy(&rsp_packet,pub_key,0x40);
      status = atECDH(&cmd_packet);
      if (status == 0) {
        exec_time_ms = atGetExecTime(4);
        status = atwake();
        if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
          atca_delay_ms(exec_time_ms);
          status = atreceive(&rsp_packet,rsp_size);
          if (status == 0) {
            if (rsp_size < 4) {
              status = (rsp_size == 0) + 0xe6;
            }
            else {
              status = isATCAError(&rsp_packet);
              if (status == 0) {
                memcpy(shared_secret,rsp_data,0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00434b90_atcab_ecdh ===== */
/* ===== UNIT BEGIN 00434cb4_atcab_get_addr BYTES=495 SHA256=e02406b14f39a1cc1fccd8c16794d16289a129683460abf4134b9f36a714f615 ===== */
/* 00434cb4 atcab_get_addr */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_get_addr(uint zone,short slot,uint block,ushort offset,ushort *addr_out)

{
  if ((addr_out == (ushort *)0x0) || ((zone & 3) == 3)) {
    return 0xe2;
  }
  *addr_out = 0;
  if ((zone & 3) == 2) {
    *addr_out = offset & 7 | slot << 3 | (ushort)((block & 0xff) << 8);
  }
  else {
    *addr_out = offset & 7 | (ushort)((block & 0xff) << 3);
  }
  return 0;
}



/* ===== UNIT END 00434cb4_atcab_get_addr ===== */
/* ===== UNIT BEGIN 00434d24_FUN_00434d24 BYTES=1731 SHA256=3628224af89620d7ee3e8a0ce2a145088720b4ff56ccc24150bc6a8bc2a06fd6 ===== */
/* 00434d24 atcab_read_data (was FUN_00434d24) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
int atcab_read_data(byte zone,ushort slot,byte block,byte offset,void *read_buf,byte read_size) __asm__("FUN_00434d24");
int atcab_read_data(byte zone,ushort slot,byte block,byte offset,void *read_buf,byte read_size)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))
#define read_addr (*( undefined2 * )( __frame + 139 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  status = atcab_get_addr(zone,slot,block,offset,&read_addr);
  if (status == 0) {
    cmd_mode = zone;
    if (read_size == 0x20) {
      cmd_mode = zone | 0x80;
    }
    cmd_param1 = read_addr;
    status = atRead(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(0xf);
      status = atwake();
      if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&rsp_packet,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(&rsp_packet);
            if (status == 0) {
              memcpy(read_buf,rsp_data,(uint)read_size);
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00434d24_FUN_00434d24 ===== */
/* ===== UNIT BEGIN 00434e2c_atcab_read_serial_number BYTES=517 SHA256=1cd17d7e64c4d0f33676d448983947cfabf02c2aab7f55fbaeac292dc57702dc ===== */
/* 00434e2c atcab_read_serial_number */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_serial_number(void *serial_out)

{
  int status;
  undefined1 serial_data [8];
  undefined1 serial_data4 [24];
  
  status = 0xe2;
  if (serial_out != (void *)0x0) {
    status = atcab_read_data(0,0,0,0,serial_data,0x20);
    if (status == 0) {
      memcpy(serial_out,serial_data,4);
      memcpy((void *)((int)serial_out + 4),serial_data4,5);
    }
  }
  return status;
}



/* ===== UNIT END 00434e2c_atcab_read_serial_number ===== */
/* ===== UNIT BEGIN 00434eb4_atcab_get_zone_size BYTES=542 SHA256=3c6a40865e0b4d8b97f5dc5c18c99dc2be970186556c44f58053763899959aa9 ===== */
/* 00434eb4 atcab_get_zone_size */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_get_zone_size(char zone,undefined4 slot,undefined4 *zone_size_out)

{
  undefined4 zone_size;
  
  if (zone_size_out == (undefined4 *)0x0) {
    return 0xe2;
  }
  if (zone == '\x01') {
    zone_size = 0x40;
  }
  else {
    zone_size = 0x58;
    if (zone != '\0') {
      if (zone != '\x02') {
        return 0xe2;
      }
      zone_size = 0x20;
    }
  }
  *zone_size_out = zone_size;
  return 0;
}



/* ===== UNIT END 00434eb4_atcab_get_zone_size ===== */
/* ===== UNIT BEGIN 00434efc_atcab_is_slot_locked BYTES=650 SHA256=0f32272a6e352f1b5e66f16e140cacadf10ee4b397719683389608ae56f46453 ===== */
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



/* ===== UNIT END 00434efc_atcab_is_slot_locked ===== */
/* ===== UNIT BEGIN 00434f84_atcab_is_locked BYTES=663 SHA256=eb9b75721a48e64d32dd1cbf91c31e37d02ccd661711d2ee44f4f962f63292fa ===== */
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



/* ===== UNIT END 00434f84_atcab_is_locked ===== */
/* ===== UNIT BEGIN 0043501c_atcab_write BYTES=1493 SHA256=f220964bf694e9ba4bf7970221682b56830a7f4c65c7c7c01fb764ebd8e0731f ===== */
/* 0043501c atcab_write */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write(char zone,undefined2 address,void *data,void *mac)

{
  int status;
  undefined4 aux_u32;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define data_buf (*( undefined1 (*)[32] )( __frame + 5 ))
#define mac_buf (*( undefined1 (*)[100] )( __frame + 37 ))

  if (data == (void *)0x0) {
    return 0xe2;
  }
  cmd_mode = zone;
  cmd_param1 = address;
  if (zone < '\0') {
    memcpy(data_buf,data,0x20);
    if (mac != (void *)0x0) {
      memcpy(mac_buf,mac,0x20);
      aux_u32 = 1;
      goto LAB_00435090;
    }
  }
  else {
    memcpy(data_buf,data,4);
  }
  aux_u32 = 0;
LAB_00435090:
  status = atWrite(&cmd_packet,aux_u32);
  if (status == 0) {
    aux_u32 = atGetExecTime(0x14);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(aux_u32);
      status = atreceive(data_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(data_buf);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 0043501c_atcab_write ===== */
/* ===== UNIT BEGIN 00435138_FUN_00435138 BYTES=726 SHA256=b683dcd86b4b8ba2404f427b1f3bf691ff383e7b1933adf62f5f7915e4dade43 ===== */
/* 00435138 atcab_write_data (was FUN_00435138) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
int atcab_write_data(byte zone,ushort slot,byte block,byte offset,void *data,char data_size) __asm__("FUN_00435138");
int atcab_write_data(byte zone,ushort slot,byte block,byte offset,void *data,char data_size)

{
  int status;
  undefined2 write_addr;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
  status = atcab_get_addr(zone,slot,block,offset,&write_addr);
  if (status == 0) {
    if (data_size == ' ') {
      zone = zone | 0x80;
    }
    status = atcab_write(zone,write_addr,data,0);
  }
  return status;
}



/* ===== UNIT END 00435138_FUN_00435138 ===== */
/* ===== UNIT BEGIN 0043519c_atcab_write_zone BYTES=470 SHA256=9fd5d9e3965e5d1ff94f2f88121ffd3b1b2fdcf7559e3f0aa3f1cc9eaeb9e9ca ===== */
/* 0043519c atcab_write_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4
atcab_write_zone(undefined1 zone,undefined2 slot,undefined1 block,undefined1 offset,
                int data,char data_size)

{
  undefined4 status;
  
  if ((data == 0) || ((data_size != '\x04' && (data_size != ' ')))) {
    return 0xe2;
  }
  status = atcab_write_data(zone,slot,block,offset,(void *)data,data_size);
  return status;
}



/* ===== UNIT END 0043519c_atcab_write_zone ===== */
/* ===== UNIT BEGIN 004351e0_atcab_read_zone BYTES=466 SHA256=7a3d4073119ad0606693f6f0a9291ae53d5d9bf13cae791978934e34ea901681 ===== */
/* 004351e0 atcab_read_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4
atcab_read_zone(undefined1 zone,undefined2 slot,undefined1 block,undefined1 offset,
               int data,char data_size)

{
  undefined4 status;
  
  if ((data == 0) || ((data_size != '\x04' && (data_size != ' ')))) {
    return 0xe2;
  }
  status = atcab_read_data(zone,slot,block,offset,(void *)data,data_size);
  return status;
}



/* ===== UNIT END 004351e0_atcab_read_zone ===== */
/* ===== UNIT BEGIN 00435224_atcab_lock BYTES=1165 SHA256=15a5b2325f0ab9c696485c108abb4bc5825fce033dd64db0e01470fc05eb86c9 ===== */
/* 00435224 atcab_lock */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_lock(undefined1 zone,undefined2 crc)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 (*)[132] )( __frame + 5 ))

  memset(&cmd_packet,0,0x8c);
  cmd_mode = zone;
  cmd_param1 = crc;
  status = atLock(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(9);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(rsp_packet);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00435224_atcab_lock ===== */
/* ===== UNIT BEGIN 004352f4_atcab_lock_config_zone BYTES=276 SHA256=99a87ef3d2030b22d8b16ee63cf8058aec81a19274f0005aa70e1324a8109eca ===== */
/* 004352f4 atcab_lock_config_zone */
/* Wave 2 A6: named the ATCA lock-mode constant used by this wrapper. */
#define k_atca_lock_mode_config 0x80 /* configuration-zone lock mode */

void atcab_lock_config_zone(void)

{
  atcab_lock(k_atca_lock_mode_config,0);
  return;
}



/* ===== UNIT END 004352f4_atcab_lock_config_zone ===== */
/* ===== UNIT BEGIN 00435300_atcab_lock_config_zone_crc BYTES=214 SHA256=a9e1245938e595f863d766f9a00f042d322ea5a5e3a3ab33b1818778fafa795a ===== */
/* 00435300 atcab_lock_config_zone_crc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_lock_config_zone_crc(undefined2 crc)

{
  atcab_lock(0,crc);
  return;
}



/* ===== UNIT END 00435300_atcab_lock_config_zone_crc ===== */
/* ===== UNIT BEGIN 0043530c_atcab_lock_data_zone BYTES=259 SHA256=ab6a60e9603372f849f296ec8f2e3fea7eb8504c78eaf11eefc01e68a09b3cf9 ===== */
/* 0043530c atcab_lock_data_zone */
/* Wave 2 A6: named the ATCA lock-mode constant used by this wrapper. */
#define k_atca_lock_mode_data 0x81 /* data-zone lock mode */

void atcab_lock_data_zone(void)

{
  atcab_lock(k_atca_lock_mode_data,0);
  return;
}



/* ===== UNIT END 0043530c_atcab_lock_data_zone ===== */
/* ===== UNIT BEGIN 00435318_atcab_lock_data_zone_crc BYTES=210 SHA256=322a4422db43b37b79e6cad4ad33e9001efcc0abddf6ed04416655e196b5cabc ===== */
/* 00435318 atcab_lock_data_zone_crc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_lock_data_zone_crc(undefined2 crc)

{
  atcab_lock(1,crc);
  return;
}



/* ===== UNIT END 00435318_atcab_lock_data_zone_crc ===== */
/* ===== UNIT BEGIN 00435324_atcab_lock_data_slot BYTES=216 SHA256=73228a040ab601fb670788e7ff4a9684374cc7db95707686a4803782929280f0 ===== */
/* 00435324 atcab_lock_data_slot */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_lock_data_slot(uint slot)

{
  atcab_lock((slot & 0x3f) << 2 | 2,0);
  return;
}



/* ===== UNIT END 00435324_atcab_lock_data_slot ===== */
/* ===== UNIT BEGIN 0043533c_atcab_sign_base BYTES=1554 SHA256=9c54e769aafa890b3e031a4aeb8a46ac115077aea7fc4baf8395d0f93fcb4690 ===== */
/* 0043533c atcab_sign_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_sign_base(undefined1 mode,undefined2 key_id,void *signature)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  int ret_status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_packet (*( byte * )( __frame + 5 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  if (signature == (void *)0x0) {
    return 0xe2;
  }
  cmd_mode = mode;
  cmd_param1 = key_id;
  status = atSign(&cmd_packet);
  ret_status = status;
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x11);
    wake_status = atwake();
    if ((wake_status == 0) && (ret_status = atsend(&cmd_packet,cmd_count), ret_status == 0)) {
      atca_delay_ms(exec_time_ms);
      ret_status = atreceive(&rsp_packet,rsp_size);
      if (ret_status == 0) {
        if (rsp_size < 4) {
          ret_status = (rsp_size == 0) + 0xe6;
        }
        else {
          ret_status = isATCAError(&rsp_packet);
          if (ret_status == 0) {
            ret_status = status;
            if (4 < rsp_packet) {
              memcpy(signature,rsp_data,rsp_packet - 3);
            }
          }
        }
      }
    }
  }
  atidle();
  return ret_status;
}



/* ===== UNIT END 0043533c_atcab_sign_base ===== */
/* ===== UNIT BEGIN 00435444_atcab_sign BYTES=477 SHA256=b1c9080084eb38bc9a53d8531257589e50d6b7d02bef8fc59736356479865267 ===== */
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



/* ===== UNIT END 00435444_atcab_sign ===== */
/* ===== UNIT BEGIN 004354bc_atcab_sign_internal BYTES=447 SHA256=cfb93ee59a048dac36d0ec4d35e9ab53db56481875210293aa6f03d4c2afc0e8 ===== */
/* 004354bc atcab_sign_internal */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sign_mode_snapshot 0x40 /* sign mode bit requesting the serial-number snapshot */

void atcab_sign_internal(undefined2 key_id,byte mode,char is_snapshot,undefined4 signature)

{
  if (is_snapshot != '\0') {
    mode = mode | k_atca_sign_mode_snapshot;
  }
  atcab_sign_base(mode,key_id,signature);
  return;
}



/* ===== UNIT END 004354bc_atcab_sign_internal ===== */
/* ===== UNIT BEGIN 004354dc_atcab_gendig BYTES=1650 SHA256=5324894166a80afb97d4ab1d02084e8a8ccd4caceb58caddda9fcd1cff4bd429 ===== */
/* 004354dc atcab_gendig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_gendig(char mode,undefined2 key_id,void *other_data,byte other_data_size)

{
  int status;
  int wake_status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define other_data_buf (*( undefined1 (*)[132] )( __frame + 5 ))

  if ((other_data_size != 0) && (other_data == (void *)0x0)) {
    return 0xe2;
  }
  cmd_mode = mode;
  cmd_param1 = key_id;
  if (mode == '\x03') {
    exec_time_ms = 0;
    if (0x1f < other_data_size) {
      memcpy(other_data_buf,other_data,0x20);
      exec_time_ms = 0;
    }
  }
  else {
    exec_time_ms = 0;
    if ((mode == '\x02') && (exec_time_ms = 0, 3 < other_data_size)) {
      exec_time_ms = 1;
      memcpy(other_data_buf,other_data,4);
    }
  }
  status = atGenDig(&cmd_packet,exec_time_ms);
  if (status == 0) {
    exec_time_ms = atGetExecTime(5);
    wake_status = atwake();
    if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(other_data_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(other_data_buf);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 004354dc_atcab_gendig ===== */
/* ===== UNIT BEGIN 00435608_atcab_read_enc BYTES=3299 SHA256=363cc21a552f9c55cc8bc219ef0b74998c88a2b5b655650f0550a4ed77572bce ===== */
/* 00435608 atcab_read_enc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */
#define k_atca_read_zone_data 0x82 /* read-data command flag with 32-byte high bit */

int atcab_read_enc(undefined2 key_id,undefined1 block,int data,int enc_key,ushort enc_key_id)

{
  int byte_idx;
  byte *data_byte_ptr;
  byte *digest_byte_ptr;
  int status;
  unsigned char __pad16[16]; unsigned char __frame[5554];
#define tempkey_digest (*( byte (*)[36] )( __frame + 0 ))
#define gen_dig_params (*( undefined1 * )( __frame + 100 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 104 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 112 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 124 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 128 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 132 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 136 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 140 ))
#define nonce_mode (*( undefined4 * )( __frame + 144 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 160 ))
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];

  uint3 unused_stack_6b;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  byte *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  byte *nonce_digest_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  status = 0xe2;
  gen_dig_key_id = 0;
  if ((data != 0) && (enc_key != 0)) {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status == 0) {
      memmove(tempkey_data4,tempkey_data8,5);
      status = atcab_challenge_seed_update(&nonce_buf0,num_in_buf);
      if (status == 0) {
        memset(tempkey_digest,0,0x24);
        nonce_digest_ptr = tempkey_digest;
        nonce_mode = 0;
        nonce_in_ptr = &nonce_buf0;
        num_in_ptr = num_in_buf;
        status = atcah_nonce(&nonce_mode);
        if (status == 0) {
          gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,enc_key_id << 8);
          gen_dig_key_id = CONCAT31(gen_dig_key_id._0_3_,(char)(enc_key_id >> 8));
          status = atcab_gendig(2,enc_key_id,&gen_dig_key_id,4);
          if (status == 0) {
            gen_dig_num_in = tempkey_data;
            gen_dig_tempkey = tempkey_digest;
            gen_dig_mode = 0;
            _local_6c = CONCAT13(2,(uint3)enc_key_id);
            gen_dig_enc_key = enc_key;
            gen_dig_other_ptr = &gen_dig_key_id;
            status = atcah_gen_dig(&gen_dig_params);
            if (status == 0) {
              status = atcab_read_zone(k_atca_read_zone_data,key_id,block,0,data,0x20);
              if (status == 0) {
                byte_idx = 0;
                do {
                  data_byte_ptr = (byte *)(data + byte_idx);
                  digest_byte_ptr = tempkey_digest + byte_idx;
                  byte_idx = byte_idx + 1;
                  *data_byte_ptr = *digest_byte_ptr ^ *data_byte_ptr;
                } while (byte_idx != 0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00435608_atcab_read_enc ===== */
/* ===== UNIT BEGIN 00435808_atcab_ecdh_enc BYTES=863 SHA256=829e2eee0cf9c0d73503aace554298be845b94028b97fd815173f148a3df9878 ===== */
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



/* ===== UNIT END 00435808_atcab_ecdh_enc ===== */
/* ===== UNIT BEGIN 004358dc_atcab_write_enc BYTES=3919 SHA256=1e0b1bb124938b0a89619f465d725e51a862d7ced7fb9a2110d1a5de2bebd5fd ===== */
/* 004358dc atcab_write_enc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */
#define k_atca_write_zone_data 0x82 /* write-data command flag for a 32-byte zone write */

int atcab_write_enc(undefined2 key_id,undefined1 block,int data,int enc_key,ushort enc_key_id)

{
  int status;
  undefined1 tempkey_digest [36];
  undefined1 write_mac [32];
  undefined1 write_data [32];
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];
  unsigned char __pad16[16]; unsigned char __frame[5478];
#define auth_params_mode (*( undefined1 (*)[2] )( __frame + 0 ))
#define auth_params_key_id (*( undefined2 * )( __frame + 2 ))
#define auth_mac_data_ptr (*( int_u * )( __frame + 8 ))
#define gen_dig_params (*( undefined1 * )( __frame + 24 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 28 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 36 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 48 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 52 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 56 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 60 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 64 ))
#define nonce_mode (*( undefined4 * )( __frame + 68 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 84 ))
#define word_addr (*( undefined2 (*)[2] )( __frame + 88 ))

  undefined1 *auth_params_num_in;

  undefined1 *auth_params_data;
  undefined1 *auth_params_mac;
  undefined1 *auth_params_tempkey;

  uint3 unused_stack_6b;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  undefined1 *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  undefined1 *nonce_digest_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  memset(write_data,0,0x20);
  memset(write_mac,0,0x20);
  gen_dig_key_id = 0;
  status = 0xe2;
  if ((data != 0) && (enc_key != 0)) {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status == 0) {
      memmove(tempkey_data4,tempkey_data8,5);
      memset(tempkey_digest,0,0x24);
      nonce_in_ptr = &nonce_buf0;
      nonce_digest_ptr = tempkey_digest;
      nonce_mode = 0;
      num_in_ptr = num_in_buf;
      status = atcab_challenge_seed_update(nonce_in_ptr,num_in_buf);
      if (status == 0) {
        status = atcah_nonce(&nonce_mode);
        gen_dig_other_ptr = &gen_dig_key_id;
        if (status == 0) {
          gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,enc_key_id << 8);
          gen_dig_key_id = CONCAT31(gen_dig_key_id._0_3_,(char)(enc_key_id >> 8));
          status = atcab_gendig(2,enc_key_id,gen_dig_other_ptr,4);
          if (status == 0) {
            gen_dig_num_in = tempkey_data;
            gen_dig_tempkey = tempkey_digest;
            gen_dig_mode = 0;
            _local_6c = CONCAT13(2,(uint3)enc_key_id);
            gen_dig_enc_key = enc_key;
            status = atcah_gen_dig(&gen_dig_params);
            if (status == 0) {
              status = atcab_get_addr(2,key_id,block,0,word_addr);
              if (status == 0) {
                auth_params_mode[0] = k_atca_write_zone_data;
                auth_params_key_id = word_addr[0];
                auth_params_num_in = tempkey_data;
                auth_params_tempkey = tempkey_digest;
                auth_mac_data_ptr = data;
                auth_params_data = write_data;
                auth_params_mac = write_mac;
                status = atcah_write_auth_mac(auth_params_mode);
                if (status == 0) {
                  status = atcab_write(auth_params_mode[0],auth_params_key_id,auth_params_data,auth_params_mac);
                }
              }
            }
          }
        }
      }
    }
  }
  return status;
}



/* ===== UNIT END 004358dc_atcab_write_enc ===== */
/* ===== UNIT BEGIN 00435b0c_atcab_read_sig BYTES=683 SHA256=91a523f54135a6a19fae92e54830c8dcb62a5b8e798e4b185bb2d0bd8aadcaec ===== */
/* 00435b0c atcab_read_sig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_sig(uint key_id,void *signature)

{
  int status;
  undefined1 block_buf [36];
  
  key_id = key_id & 0xff;
  if (signature == (void *)0x0) {
    status = 0xe1;
  }
  else {
    status = 0xe1;
    if (key_id - 8 < 8) {
      status = atcab_read_data(2,key_id,0,0,block_buf,0x20);
      if (status == 0) {
        memcpy(signature,block_buf,0x20);
        status = atcab_read_data(2,key_id,1,0,block_buf,0x20);
        if (status == 0) {
          memcpy((void *)((int)signature + 0x20),block_buf,0x20);
        }
      }
    }
  }
  return status;
}



/* ===== UNIT END 00435b0c_atcab_read_sig ===== */
/* ===== UNIT BEGIN 00435be0_atcab_get_pubkey BYTES=242 SHA256=98c3a6e8cac942e6e93102c342c26ad07867e5d55ba6a643a1f1d43a5f6d11a8 ===== */
/* 00435be0 atcab_get_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_get_pubkey(undefined2 key_id,undefined4 pubkey_out)

{
  atcab_genkey_base(0,key_id,0,pubkey_out);
  return;
}



/* ===== UNIT END 00435be0_atcab_get_pubkey ===== */
/* ===== UNIT BEGIN 00435bf4_atcab_priv_write BYTES=4729 SHA256=0980564fdb2b3051711ebc46a7f450da46e4bb58b36e8ca64a16f92d4d23334d ===== */
/* 00435bf4 atcab_priv_write */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */

int atcab_priv_write(ushort key_id,void *priv_key,byte write_key_id,int write_key)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( ushort * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))
#define auth_params_mode (*( undefined1 (*)[2] )( __frame + 307 ))
#define auth_params_key_id (*( ushort * )( __frame + 309 ))
#define gen_dig_params (*( undefined2 * )( __frame + 331 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 335 ))
#define gen_dig_key (*( int_u * )( __frame + 343 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 355 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 359 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 363 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 367 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 371 ))
#define nonce_mode (*( undefined4 * )( __frame + 375 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 391 ))

#define priv_cmd_data (*( undefined1 (*)[36] )( __frame + 5 ))
#define priv_cmd_mac (*( undefined1 (*)[96] )( __frame + 41 ))

#define enc_priv_key (*( undefined1 (*)[36] )( __frame + 139 ))
#define tempkey_digest (*( undefined1 (*)[36] )( __frame + 175 ))
#define mac_buf (*( undefined1 (*)[32] )( __frame + 211 ))
#define num_in_buf (*( undefined1 (*)[32] )( __frame + 243 ))
#define tempkey_data (*( undefined1 (*)[4] )( __frame + 275 ))
#define tempkey_data4 (*( undefined1 (*)[4] )( __frame + 279 ))
#define tempkey_data8 (*( undefined1 (*)[24] )( __frame + 283 ))

  undefined1 *auth_params_num_in;
  void *auth_params_data;
  undefined1 *auth_params_enc_data;
  undefined1 *auth_params_mac;
  undefined1 *auth_params_tempkey;

  ushort unused_stack_6a;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  undefined1 *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  undefined1 *nonce_digest_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  memset(enc_priv_key,0,0x24);
  memset(mac_buf,0,0x20);
  gen_dig_key_id = 0;
  if (0xf < key_id) {
    return 0xe2;
  }
  if (priv_key == (void *)0x0) {
    return 0xe2;
  }
  if (write_key == 0) {
    cmd_mode = 0;
    cmd_param1 = key_id;
    memcpy(priv_cmd_data,priv_key,0x24);
    memset(priv_cmd_mac,0,0x20);
  }
  else {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status != 0) goto LAB_00435ea4;
    memmove(tempkey_data4,tempkey_data8,5);
    status = atcab_challenge_seed_update(&nonce_buf0,num_in_buf);
    if (status != 0) goto LAB_00435ea4;
    memset(tempkey_digest,0,0x24);
    nonce_digest_ptr = tempkey_digest;
    nonce_mode = 0;
    nonce_in_ptr = &nonce_buf0;
    num_in_ptr = num_in_buf;
    status = atcah_nonce(&nonce_mode);
    if (status != 0) goto LAB_00435ea4;
    gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,(ushort)write_key_id << 8);
    status = atcab_gendig(2,write_key_id,&gen_dig_key_id,4);
    if (status != 0) goto LAB_00435ea4;
    gen_dig_num_in = tempkey_data;
    gen_dig_tempkey = tempkey_digest;
    gen_dig_mode = 0;
    _local_6c = CONCAT22(0x200,(ushort)write_key_id);
    gen_dig_key = write_key;
    gen_dig_other_ptr = &gen_dig_key_id;
    status = atcah_gen_dig(&gen_dig_params);
    if (status != 0) goto LAB_00435ea4;
    auth_params_num_in = tempkey_data;
    auth_params_tempkey = tempkey_digest;
    auth_params_mode[0] = 0x40;
    auth_params_key_id = key_id;
    auth_params_data = priv_key;
    auth_params_enc_data = enc_priv_key;
    auth_params_mac = mac_buf;
    status = atcah_privwrite_auth_mac(auth_params_mode);
    if (status != 0) goto LAB_00435ea4;
    cmd_mode = 0x40;
    cmd_param1 = key_id;
    memcpy(priv_cmd_data,enc_priv_key,0x24);
    memcpy(priv_cmd_mac,mac_buf,0x20);
  }
  status = atPrivWrite(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0xd);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(priv_cmd_data,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(priv_cmd_data);
        }
      }
    }
  }
LAB_00435ea4:
  atidle();
  return status;
}



/* ===== UNIT END 00435bf4_atcab_priv_write ===== */
/* ===== UNIT BEGIN 00435ee0_atcab_write_pubkey BYTES=1024 SHA256=d45f2572c3c4acb829160b13475d1b1d8b698aa5a3d5d5bc8dc579ef7c6b2e94 ===== */
/* 00435ee0 atcab_write_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_pubkey(uint slot,void *pubkey)

{
  int status;
  undefined1 block_data [4];
  undefined1 block_data4 [4];
  undefined1 block_data8 [24];
  
  slot = slot & 0xffff;
  if (pubkey == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (slot - 8 < 8) {
      memset(block_data,0,0x20);
      memcpy(block_data4,pubkey,0x1c);
      status = atcab_write_data(2,slot,0,0,block_data,0x20);
      if (status == 0) {
        memset(block_data,0,0x20);
        memcpy(block_data,(void *)((int)pubkey + 0x1c),4);
        memcpy(block_data8,(void *)((int)pubkey + 0x20),0x18);
        status = atcab_write_data(2,slot,1,0,block_data,0x20);
        if (status == 0) {
          memset(block_data,0,0x20);
          memcpy(block_data,(void *)((int)pubkey + 0x38),8);
          status = atcab_write_data(2,slot,2,0,block_data,0x20);
        }
      }
    }
  }
  return status;
}



/* ===== UNIT END 00435ee0_atcab_write_pubkey ===== */
/* ===== UNIT BEGIN 00436010_atcab_read_pubkey BYTES=953 SHA256=9b17bc67efacf6d6080a1a3fb817024ebdc3284c1ee64ecd2ad12807770da794 ===== */
/* 00436010 atcab_read_pubkey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_pubkey(uint slot,void *pubkey)

{
  int status;
  undefined1 block_buf [4];
  undefined1 block_buf4 [4];
  undefined1 block_buf8 [28];
  
  slot = slot & 0xffff;
  if (pubkey == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (slot - 8 < 8) {
      status = atcab_read_data(2,slot,0,0,block_buf,0x20);
      if (status == 0) {
        memcpy(pubkey,block_buf4,0x1c);
        status = atcab_read_data(2,slot,1,0,block_buf,0x20);
        if (status == 0) {
          memcpy((void *)((int)pubkey + 0x1c),block_buf,4);
          memcpy((void *)((int)pubkey + 0x20),block_buf8,0x18);
          status = atcab_read_data(2,slot,2,0,block_buf,0x20);
          if (status == 0) {
            memcpy((void *)((int)pubkey + 0x38),block_buf,8);
          }
        }
      }
    }
  }
  return status;
}



/* ===== UNIT END 00436010_atcab_read_pubkey ===== */
/* ===== UNIT BEGIN 0043612c_atcab_write_bytes_zone BYTES=1883 SHA256=44444f8712f651b9bddc898fc532b6048c0d3b3e59c74d4c850882cbdb7229b6 ===== */
/* 0043612c atcab_write_bytes_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_bytes_zone(byte zone,ushort slot,uint offset,int data,uint length)

{
  int status;
  uint data_idx;
  uint block;
  uint block_offset;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define zone_size (*( uint (*)[2] )( __frame + 0 ))
  zone_size[0] = 0;
  if (zone < 3) {
    if ((((zone != 2) || (status = 0xe2, slot < 0x10)) && (status = 0, length != 0)) &&
       ((status = 0xe2, data != 0 && (status = 0xe2, ((length | offset) & 3) == 0)))) {
      status = atcab_get_zone_size(zone,slot,zone_size);
      if ((status == 0) && (status = 0xe2, length + offset <= zone_size[0])) {
        block = offset >> 5;
        block_offset = (offset & 0x1f) >> 2;
        data_idx = 0;
LAB_004361f8:
        status = 0;
        if (data_idx < length) {
          if ((block_offset == 0) && (0x1f < length - data_idx)) {
            if ((zone != 0) || (block != 2)) {
              status = atcab_write_zone(zone,slot,block & 0xff,0,data + data_idx,0x20);
              data_idx = data_idx + 0x20;
              if (status != 0) {
                return status;
              }
              block = block + 1;
              goto LAB_004361f8;
            }
LAB_0043628c:
            status = atcab_write_zone(zone,slot,block & 0xff,block_offset,data + data_idx,4);
            if (status != 0) {
              return status;
            }
          }
          else if ((zone != 0) || ((block != 2 || (block_offset != 5)))) goto LAB_0043628c;
          block_offset = block_offset + 1;
          data_idx = data_idx + 4;
          if (block_offset == 8) {
            block = block + 1;
            block_offset = 0;
          }
          goto LAB_004361f8;
        }
      }
    }
  }
  else {
    status = 0xe2;
  }
  return status;
}



/* ===== UNIT END 0043612c_atcab_write_bytes_zone ===== */
/* ===== UNIT BEGIN 004362e4_atcab_read_bytes_zone BYTES=2000 SHA256=f6272d2b5c6f46c5edb75915f37baa70818b510f113f8173f923d304fd8541ee ===== */
/* 004362e4 atcab_read_bytes_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_bytes_zone(byte zone,ushort slot,uint offset,int data,uint length)

{
  int read_size;
  int status;
  int offset_in_block;
  uint data_idx;
  uint block;
  uint block_offset;
  undefined1 block_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[24];
#define zone_size (*( uint (*)[2] )( __frame + 0 ))
#define copy_len (*( size_t * )( __frame + 8 ))

  zone_size[0] = 0;
  if (zone < 3) {
    if ((zone == 2) && (0xf < slot)) {
      return 0xe2;
    }
    if (length == 0) {
      return 0;
    }
    if (data != 0) {
      read_size = atcab_get_zone_size(zone,slot,zone_size);
      if (read_size != 0) {
        return read_size;
      }
      if (zone_size[0] < length + offset) {
        return 0xe2;
      }
      block = offset >> 5;
      read_size = 0x20;
      block_offset = 0;
      data_idx = 0;
      while( true ) {
        if (length <= data_idx) {
          return 0;
        }
        if ((read_size == 0x20) && (zone_size[0] + block * -0x20 < 0x20)) {
          block_offset = data_idx + offset >> 2 & 7;
          read_size = 4;
        }
        status = atcab_read_zone(zone,slot,block & 0xff,block_offset & 0xff,block_buf,read_size);
        if (status != 0) break;
        status = block_offset + block * 8;
        offset_in_block = 0;
        if ((uint)(status * 4) < offset) {
          offset_in_block = offset + status * -4;
        }
        copy_len = read_size - offset_in_block;
        if (length - data_idx < (uint)(read_size - offset_in_block)) {
          copy_len = length - data_idx;
        }
        memcpy((void *)(data + data_idx),block_buf + offset_in_block,copy_len);
        data_idx = data_idx + copy_len;
        if (read_size == 0x20) {
          block = block + 1;
        }
        else {
          block_offset = block_offset + 1;
        }
      }
      return status;
    }
  }
  return 0xe2;
}



/* ===== UNIT END 004362e4_atcab_read_bytes_zone ===== */
/* ===== UNIT BEGIN 004364ac_atcab_read_config_zone BYTES=327 SHA256=8cd9714e3ce63d911a2c1ccb6dea3f8e638e448d887da01b4c9689656e476ebb ===== */
/* 004364ac atcab_read_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_read_config_zone(int config_out)

{
  undefined4 status;
  
  status = 0xe2;
  if (config_out != 0) {
    status = atcab_read_bytes_zone(0,0,0,config_out,0x58);
  }
  return status;
}



/* ===== UNIT END 004364ac_atcab_read_config_zone ===== */
/* ===== UNIT BEGIN 004364e8_atcab_cmp_config_zone BYTES=673 SHA256=aac7ae0dc612ed250d4d0a0507bfeec098ba59721b185f48b6c65caa0f1eedfc ===== */
/* 004364e8 atcab_cmp_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_cmp_config_zone(int config_data,undefined1 *is_equal_out)

{
  int cmp_result;
  int status;
  undefined1 config_buf [16];
  undefined1 config_buf10 [112];
  
  if (config_data == 0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (is_equal_out != (undefined1 *)0x0) {
      *is_equal_out = 0;
      status = atcab_read_config_zone(config_buf);
      if ((status == 0) && (cmp_result = memcmp(config_buf10,(void *)(config_data + 0x10),0x24), cmp_result == 0)) {
        *is_equal_out = 1;
      }
    }
  }
  return status;
}



/* ===== UNIT END 004364e8_atcab_cmp_config_zone ===== */
/* ===== UNIT BEGIN 00436564_atcab_mac BYTES=1570 SHA256=6b01dbe65db709c33199b77b5ad712068b304305a684c188c14196110a2b3888 ===== */
/* 00436564 atcab_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_mac(byte mode,undefined2 key_id,void *challenge,void *mac_out)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define work_buf (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  if (mac_out == (void *)0x0) {
    status = 0xe2;
  }
  else {
    cmd_mode = mode;
    cmd_param1 = key_id;
    if ((mode & 1) == 0) {
      if (challenge == (void *)0x0) {
        return 0xe2;
      }
      memcpy(&work_buf,challenge,0x20);
    }
    status = atMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(10);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&work_buf,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(&work_buf);
            if (status == 0) {
              memcpy(mac_out,rsp_data,0x20);
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00436564_atcab_mac ===== */
/* ===== UNIT BEGIN 00436678_atcab_checkmac BYTES=1786 SHA256=4835f82a0e042903ced21b9bd7fdc5b1874d3d15efd54d4821fc0a6010cf21a5 ===== */
/* 00436678 atcab_checkmac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_checkmac(byte mode,undefined2 key_id,void *challenge,void *response,void *other_data)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define challenge_buf (*( undefined1 (*)[32] )( __frame + 5 ))
#define response_buf (*( undefined1 (*)[32] )( __frame + 37 ))
#define other_data_buf (*( undefined1 (*)[68] )( __frame + 69 ))

  if ((response == (void *)0x0) || (other_data == (void *)0x0)) {
    status = 0xe2;
  }
  else if (((mode & 1) != 0) || (status = 0xe2, challenge != (void *)0x0)) {
    cmd_mode = mode;
    cmd_param1 = key_id;
    if (challenge == (void *)0x0) {
      memset(challenge_buf,0,0x20);
    }
    else {
      memcpy(challenge_buf,challenge,0x20);
    }
    memcpy(response_buf,response,0x20);
    memcpy(other_data_buf,other_data,0xd);
    status = atCheckMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(1);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(challenge_buf,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(challenge_buf);
          }
        }
      }
    }
    atidle();
  }
  return status;
}



/* ===== UNIT END 00436678_atcab_checkmac ===== */
/* ===== UNIT BEGIN 004367ac_atcab_hmac BYTES=1585 SHA256=769410f2f06c76c8471c4cd9e316a1713fbb5514a744077eb71dffb6e665a212 ===== */
/* 004367ac atcab_hmac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_hmac(undefined1 mode,undefined2 key_id,void *digest_out)

{
  undefined4 exec_time_ms;
  int wake_status;
  int status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 * )( __frame + 5 ))
#define rsp_data (*( undefined1 (*)[131] )( __frame + 6 ))

  status = 0xe2;
  if (digest_out != (void *)0x0) {
    cmd_mode = mode;
    cmd_param1 = key_id;
    status = atHMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(3);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&rsp_packet,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = 0xe7;
            if (rsp_size == 0) goto LAB_00436884;
          }
          else {
            status = isATCAError(&rsp_packet);
            if (status != 0) goto LAB_00436884;
            if (rsp_size == 0x23) {
              memcpy(digest_out,rsp_data,0x20);
              goto LAB_00436884;
            }
          }
          status = 0xe6;
        }
      }
    }
  }
LAB_00436884:
  atidle();
  return status;
}



/* ===== UNIT END 004367ac_atcab_hmac ===== */
/* ===== UNIT BEGIN 004368a8_atcab_derivekey BYTES=1262 SHA256=55b23571c41bcf1d3143733c803801c01d852305d702262f4c4f6eace619c2d2 ===== */
/* 004368a8 atcab_derivekey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_derivekey(undefined1 mode,undefined2 key_id,void *mac_in)

{
  int status;
  undefined4 exec_time_ms;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define mac_in_buf (*( undefined1 (*)[132] )( __frame + 5 ))

  cmd_mode = mode;
  cmd_param1 = key_id;
  if (mac_in != (void *)0x0) {
    memcpy(mac_in_buf,mac_in,0x20);
  }
  status = atDeriveKey(&cmd_packet,mac_in != (void *)0x0);
  if (status == 0) {
    exec_time_ms = atGetExecTime(3);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(mac_in_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(mac_in_buf);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 004368a8_atcab_derivekey ===== */
/* ===== UNIT BEGIN 0043697c_atcab_sha_base BYTES=353 SHA256=1db7ca470a53a4a8d9710fe1044d8f1b17b12b795c8a5f04533f0491bf358203 ===== */
/* 0043697c atcab_sha_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcab_sha_base(undefined1 opcode,ushort length,int data)

{
  undefined4 status;
  
  if ((length == 0) || ((data != 0 && (length < 0x41)))) {
    status = atcab_sha_send_cmd(opcode);
    return status;
  }
  return 0xe2;
}



/* ===== UNIT END 0043697c_atcab_sha_base ===== */
/* ===== UNIT BEGIN 004369ac_atcab_sha_start BYTES=107 SHA256=a6a1e2ac89167fc7a3d6fcc53b5134be2df6a8fe104d6fe8086d6cb2cf9d116d ===== */
/* 004369ac atcab_sha_start */

void atcab_sha_start(void)

{
  atcab_sha_send_cmd(0,0,0,0);
  return;
}



/* ===== UNIT END 004369ac_atcab_sha_start ===== */
/* ===== UNIT BEGIN 004369c0_atcab_sha_update BYTES=207 SHA256=eb790c962d3a782c0896a084ec1fe61289c458744dbfcc9355f6b3a1f2f5712d ===== */
/* 004369c0 atcab_sha_update */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_sha_update(undefined4 data)

{
  atcab_sha_base(1,0x40,data,0);
  return;
}



/* ===== UNIT END 004369c0_atcab_sha_update ===== */
/* ===== UNIT BEGIN 004369d4_atcab_sha_end BYTES=244 SHA256=f546016bf1ddd7c1f78ab1ee8a6008b364c6a2166c892aef41259391f87826a5 ===== */
/* 004369d4 atcab_sha_end */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_sha_end(undefined4 digest,undefined2 length,undefined4 data)

{
  atcab_sha_base(2,length,data,digest);
  return;
}



/* ===== UNIT END 004369d4_atcab_sha_end ===== */
/* ===== UNIT BEGIN 004369e4_atcab_hw_sha2_256_init BYTES=223 SHA256=9906479be7236ab59a92780e3c39d53eab8302f327ef34e1e972c00a1e498ec3 ===== */
/* 004369e4 atcab_hw_sha2_256_init */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256_init(void *ctx)

{
  memset(ctx,0,0xa8);
  atcab_sha_start();
  return;
}



/* ===== UNIT END 004369e4_atcab_hw_sha2_256_init ===== */
/* ===== UNIT BEGIN 00436a04_atcab_hw_sha2_256_update BYTES=1083 SHA256=18d176a674943a16a832c6590a5faff15e8a2704235d96d91b1c70a074671d90 ===== */
/* 00436a04 atcab_hw_sha2_256_update */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_hw_sha2_256_update(int_u *ctx,void *data,uint length)

{
  uint aux_u32;
  int status;
  uint copy_len;
  
  aux_u32 = 0x40 - ctx[1];
  copy_len = length;
  if (aux_u32 < length) {
    copy_len = aux_u32;
  }
  memcpy((void *)((int)ctx + ctx[1] + 8),data,copy_len);
  if (length + ctx[1] < 0x40) {
    ctx[1] = length + ctx[1];
LAB_00436af4:
    status = 0;
  }
  else {
    status = atcab_sha_update(ctx + 2);
    if (status == 0) {
      aux_u32 = 0;
      do {
        if (aux_u32 == length - copy_len >> 6) {
          status = (aux_u32 + 1) * 0x40;
          aux_u32 = length - copy_len & 0x3f;
          *ctx = *ctx + status;
          ctx[1] = aux_u32;
          memcpy(ctx + 2,(void *)((int)data + status + -0x40 + copy_len),aux_u32);
          goto LAB_00436af4;
        }
        status = atcab_sha_update((int)data + aux_u32 * 0x40 + copy_len);
        aux_u32 = aux_u32 + 1;
      } while (status == 0);
    }
  }
  return status;
}



/* ===== UNIT END 00436a04_atcab_hw_sha2_256_update ===== */
/* ===== UNIT BEGIN 00436b24_atcab_hw_sha2_256_finish BYTES=1035 SHA256=837b30462cf60584439a35ed723923659b86b6138747cae4f5d5a9e0ab39dfcf ===== */
/* 00436b24 atcab_hw_sha2_256_finish */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256_finish(uint *ctx,undefined4 digest)

{
  uint block_len;
  uint bit_count;
  uint pad_len;
  int aux_i32;
  
  block_len = ctx[1];
  bit_count = block_len + *ctx;
  ctx[1] = block_len + 1;
  pad_len = -block_len - 9 & 0x3f;
  *ctx = bit_count;
  *(undefined1 *)((int)ctx + block_len + 8) = 0x80;
  memset((void *)((int)ctx + block_len + 9),0,pad_len + 4);
  aux_i32 = pad_len + ctx[1];
  *(char *)((int)ctx + aux_i32 + 0xc) = (char)((bit_count & 0x1fffffff) >> 0x15);
  *(char *)((int)ctx + aux_i32 + 0xd) = (char)((bit_count & 0x1fffffff) >> 0xd);
  *(char *)((int)ctx + aux_i32 + 0xe) = (char)((bit_count & 0x1fffffff) >> 5);
  ctx[1] = aux_i32 + 8;
  *(char *)((int)ctx + aux_i32 + 0xf) = (char)bit_count * '\b';
  aux_i32 = atcab_sha_base(1,0x40,ctx + 2,digest);
  if ((aux_i32 == 0) && (0x40 < ctx[1])) {
    atcab_sha_base(1,0x40,ctx + 0x12,digest);
    return;
  }
  return;
}



/* ===== UNIT END 00436b24_atcab_hw_sha2_256_finish ===== */
/* ===== UNIT BEGIN 00436c30_atcab_hw_sha2_256 BYTES=447 SHA256=75862ae2b2ecb0ca3ad23208d9846f6a2e631f34afff1382201920fddf358b9a ===== */
/* 00436c30 atcab_hw_sha2_256 */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_hw_sha2_256(undefined4 data,undefined4 length,undefined4 digest)

{
  int status;
  undefined1 ctx [168];
  
  status = atcab_hw_sha2_256_init(ctx);
  if (status == 0) {
    status = atcab_hw_sha2_256_update(ctx,data,length);
    if (status == 0) {
      atcab_hw_sha2_256_finish(ctx,digest);
    }
  }
  return;
}



/* ===== UNIT END 00436c30_atcab_hw_sha2_256 ===== */
/* ===== UNIT BEGIN 00436c94_atcab_sha BYTES=212 SHA256=97f74105823c5c2995da9c71ae4d5c0f8b313b13e23bfd69a1b25612147c9303 ===== */
/* 00436c94 atcab_sha */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcab_sha(undefined2 length,undefined4 data)

{
  atcab_hw_sha2_256(data,length);
  return;
}



/* ===== UNIT END 00436c94_atcab_sha ===== */
/* ===== UNIT BEGIN 00436ca4_atcab_updateextra BYTES=1222 SHA256=b272ab257d063019b456e5597ad16c531b40ee124bedb76ac5baada3063e1362 ===== */
/* 00436ca4 atcab_updateextra */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_updateextra(undefined1 mode,undefined2 value)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  unsigned char __pkt[1024];
#define __frame ((unsigned char *)__pkt + 1)
#define cmd_packet (*( undefined1 * )__pkt)
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

#define rsp_packet (*( undefined1 (*)[132] )( __frame + 5 ))

  memset(&cmd_packet,0,0x8c);
  cmd_mode = mode;
  cmd_param1 = value;
  status = atUpdateExtra(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x12);
    wake_status = atwake();
    if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(rsp_packet);
        }
      }
    }
  }
  atidle();
  return status;
}



/* ===== UNIT END 00436ca4_atcab_updateextra ===== */
/* ===== UNIT BEGIN 00436d74_atcab_write_config_zone BYTES=557 SHA256=fa4f1f8738f23ed991acfc4d7f7d9d489e4b04720ad86dcd7ac3d3e19cd5c33f ===== */
/* 00436d74 atcab_write_config_zone */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write_config_zone(int config_data)

{
  int status;
  
  if (config_data == 0) {
    status = 0xe2;
  }
  else {
    status = atcab_write_bytes_zone(0,0,0x10,config_data + 0x10,0x48);
    if ((status == 0) && (status = atcab_updateextra(0,*(undefined1 *)(config_data + 0x54)), status == 0))
    {
      status = atcab_updateextra(1,*(undefined1 *)(config_data + 0x55));
      return status;
    }
  }
  return status;
}



/* ===== UNIT END 00436d74_atcab_write_config_zone ===== */
/* ===== UNIT BEGIN 004392a8_atcab_read_encrypted BYTES=3136 SHA256=2ae13c5e82bb71e1e04f14bfc768d53de768f66597658c8937112d17c90ab6af ===== */
/* 004392a8 atcab_read_encrypted */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */

int atcab_read_encrypted(ushort key_id,void *data_out,byte enc_key_id,int enc_key)

{
  int status;
  undefined1 data_copy [32];
  undefined1 pad_buf [102];
  undefined1 nonce_digest [36];
  undefined1 read_data [32];
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];
  unsigned char __pad16[16]; unsigned char __frame[5462];
#define gen_dig_params (*( undefined2 * )( __frame + 0 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 4 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 12 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 24 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 28 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 32 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 36 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 40 ))
#define nonce_mode (*( undefined4 * )( __frame + 44 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 68 ))
  ushort unused_stack_66;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  undefined1 *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  undefined1 *nonce_digest_ptr;
  undefined1 *decrypt_data_ptr;
  undefined1 *decrypt_tempkey_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  memset(read_data,0,0x20);
  gen_dig_key_id = 0;
  if (0xf < key_id) {
    return 0xe2;
  }
  if (data_out == (void *)0x0) {
    return 0xe2;
  }
  if (enc_key == 0) {
    memcpy(data_copy,data_out,0x20);
    memset(pad_buf,0,0x20);
  }
  else {
    status = atcab_read_zone(0,0,0,0,tempkey_data,0x20);
    if (status != 0) {
      return status;
    }
    memmove(tempkey_data4,tempkey_data8,5);
    status = atcab_nonce_rand(&nonce_buf0,num_in_buf);
    if (status != 0) {
      return status;
    }
    memset(nonce_digest,0,0x24);
    nonce_digest_ptr = nonce_digest;
    nonce_mode = 0;
    nonce_in_ptr = &nonce_buf0;
    num_in_ptr = num_in_buf;
    status = atcah_nonce(&nonce_mode);
    gen_dig_other_ptr = &gen_dig_key_id;
    if (status != 0) {
      return status;
    }
    gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,(ushort)enc_key_id << 8);
    status = atcab_gendig(2,enc_key_id,gen_dig_other_ptr,4);
    if (status != 0) {
      return status;
    }
    gen_dig_num_in = tempkey_data;
    gen_dig_tempkey = nonce_digest;
    gen_dig_mode = 0;
    _local_68 = CONCAT22(0x200,(ushort)enc_key_id);
    gen_dig_enc_key = enc_key;
    status = atcah_gen_dig(&gen_dig_params);
    if (status != 0) {
      return status;
    }
  }
  status = atcab_read_bytes_zone(2,key_id,0,read_data,0x20);
  if (status == 0) {
    decrypt_tempkey_ptr = nonce_digest;
    decrypt_data_ptr = read_data;
    status = atcah_decrypt(&decrypt_data_ptr);
    if (status == 0) {
      memcpy(data_out,read_data,0x20);
      status = 0;
    }
  }
  return status;
}



/* ===== UNIT END 004392a8_atcab_read_encrypted ===== */
