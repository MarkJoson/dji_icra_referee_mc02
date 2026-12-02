/* Cluster: misc_4
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00436df0_atGetExecTime BYTES=220 SHA256=f937197c26b0360a415e6eed72862d5088c86fda27fae7babb2facdd09065553 ===== */
/* 00436df0 atGetExecTime */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined2 atGetExecTime(int cmd_index)

{
  return *(undefined2 *)(exectimes_204a + cmd_index * 2);
}



/* ===== UNIT END 00436df0_atGetExecTime ===== */
/* ===== UNIT BEGIN 00436e0c_atCRC BYTES=761 SHA256=c7930cd69473097dfe9ebe3ee8ea7cad6408a91ac7b459bc8d392a3ab4db3f3b ===== */
/* 00436e0c atCRC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_crc_poly 0x8005 /* ATCA CRC-16 polynomial */

void atCRC(int length,byte *data,undefined1 *crc_out)

{
  uint crc;
  byte bit_mask;
  byte *data_end;
  int bit_count;
  uint crc_bit;
  
  data_end = data + length;
  crc = 0;
  for (; bit_count = 8, data != data_end; data = data + 1) {
    bit_mask = 1;
    do {
      crc_bit = crc >> 0xf;
      crc = (crc & 0x7fff) << 1;
      if (((bit_mask & *data) != 0) != crc_bit) {
        crc = crc ^ k_atca_crc_poly;
      }
      bit_count = bit_count + -1;
      bit_mask = bit_mask << 1;
    } while (bit_count != 0);
  }
  *crc_out = (char)crc;
  crc_out[1] = (char)(crc >> 8);
  return;
}



/* ===== UNIT END 00436e0c_atCRC ===== */
/* ===== UNIT BEGIN 00436e68_atCalcCrc BYTES=270 SHA256=c35720be9878c5ce91cea9d40689ab570e245d8d55c859939c8f69e6b78fff1d ===== */
/* 00436e68 atCalcCrc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atCalcCrc(int packet)

{
  uint crc_len;
  
  crc_len = *(byte *)(packet + 1) - 2 & 0xff;
  atCRC(crc_len,packet + 1,packet + 1 + crc_len);
  return;
}



/* ===== UNIT END 00436e68_atCalcCrc ===== */
/* ===== UNIT BEGIN 00436e84_atCheckMAC BYTES=473 SHA256=bf8390e428c7c8f97ba88949241d8fc72f7c60c00c38a17b463b9c8ba9d88427 ===== */
/* 00436e84 atCheckMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_checkmac_opcode 0x28 /* CheckMac command opcode */

undefined4 atCheckMAC(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_checkmac_opcode;
  *(undefined1 *)(packet + 1) = 0x54;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00436e84_atCheckMAC ===== */
/* ===== UNIT BEGIN 00436ed4_atCounter BYTES=465 SHA256=e80eeef6c44aedee0ae149155364af49b6cb4c4ab3250b8ad7dc1f0bd630243d ===== */
/* 00436ed4 atCounter */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_counter_opcode 0x24 /* Counter command opcode */

undefined4 atCounter(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_counter_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 7;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00436ed4_atCounter ===== */
/* ===== UNIT BEGIN 00436f24_atDeriveKey BYTES=575 SHA256=02a34331c465ffd284daef9917157af34109d7d1fb3b08bdb20a67cb9285f79a ===== */
/* 00436f24 atDeriveKey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_derivekey_opcode 0x1c /* DeriveKey command opcode */

undefined4 atDeriveKey(int packet,char has_mac)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_derivekey_opcode;
  count = 0x27;
  if (has_mac == '\0') {
    count = 7;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00436f24_atDeriveKey ===== */
/* ===== UNIT BEGIN 00436f80_atECDH BYTES=456 SHA256=4a86777bd3a6825804c92f413f43fecab5d70c4af403bfdd2c5dd781348057bb ===== */
/* 00436f80 atECDH */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_ecdh_opcode 0x43 /* ECDH command opcode */

undefined4 atECDH(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_ecdh_opcode;
  *(undefined1 *)(packet + 1) = 0x47;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00436f80_atECDH ===== */
/* ===== UNIT BEGIN 00436fd0_atGenDig BYTES=645 SHA256=4dc6abd7801eb08d9389ecfbab36e8c70bcb2fc2e4fee9712e88697335a6969c ===== */
/* 00436fd0 atGenDig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_opcode 0x15 /* GenDig command opcode */

undefined4 atGenDig(int packet,char has_data)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_gendig_opcode;
  if (*(char *)(packet + 3) == '\x03') {
    count = 0x27;
  }
  else {
    count = 0xb;
    if (has_data == '\0') {
      count = 7;
    }
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00436fd0_atGenDig ===== */
/* ===== UNIT BEGIN 00437040_atGenKey BYTES=634 SHA256=81e7517d01b21d658f298ae9719a5fb5d65cefc8e313be7ddbc6bac362a5d070 ===== */
/* 00437040 atGenKey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_genkey_opcode 0x40 /* GenKey command opcode */

undefined4 atGenKey(int packet)

{
  undefined2 rsp_size;
  
  *(undefined1 *)(packet + 2) = k_atca_genkey_opcode;
  if ((*(byte *)(packet + 3) & 0x10) == 0) {
    *(undefined1 *)(packet + 1) = 7;
    rsp_size = 0x4b;
  }
  else {
    *(undefined1 *)(packet + 1) = 10;
    rsp_size = 4;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00437040_atGenKey ===== */
/* ===== UNIT BEGIN 004370ac_atHMAC BYTES=453 SHA256=c1e52dbc6f2a86e32917f68137e7d60ddacf4604e661648ff0b355fa6d010c11 ===== */
/* 004370ac atHMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_hmac_opcode 0x11 /* HMAC command opcode */

undefined4 atHMAC(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_hmac_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004370ac_atHMAC ===== */
/* ===== UNIT BEGIN 004370fc_atInfo BYTES=450 SHA256=1f97a7a00d041b0886f20240be7771d24aa448d0d68cb2e1e72260e10fd04098 ===== */
/* 004370fc atInfo */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_info_opcode 0x30 /* Info command opcode */

undefined4 atInfo(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_info_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 7;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004370fc_atInfo ===== */
/* ===== UNIT BEGIN 0043714c_atLock BYTES=450 SHA256=7877b8da8d41b1395ab4111f08764e60fe6cbd381d39a84ce7a81d7e97c81af1 ===== */
/* 0043714c atLock */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_lock_opcode 0x17 /* Lock command opcode */

undefined4 atLock(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_lock_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 0043714c_atLock ===== */
/* ===== UNIT BEGIN 0043719c_atMAC BYTES=564 SHA256=e9e11536177caff3a03da27dae04b52d06e86a99f1b7f1829daee722546f9348 ===== */
/* 0043719c atMAC */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_mac_opcode 8 /* MAC command opcode */

undefined4 atMAC(int packet)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_mac_opcode;
  if ((*(byte *)(packet + 3) & 1) == 0) {
    count = 0x27;
  }
  else {
    count = 7;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 0043719c_atMAC ===== */
/* ===== UNIT BEGIN 00437200_atNonce BYTES=702 SHA256=f7f6223d64b4ab7dc3ea1c65f2cea41f41a8c6f01c3d270b58c76e3916e198dd ===== */
/* 00437200 atNonce */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_nonce_opcode 0x16 /* Nonce command opcode */

undefined4 atNonce(int packet)

{
  undefined2 rsp_size;
  byte mode;
  
  mode = *(byte *)(packet + 3) & 3;
  *(undefined1 *)(packet + 2) = k_atca_nonce_opcode;
  if (mode < 2) {
    *(undefined1 *)(packet + 1) = 0x1b;
    rsp_size = 0x23;
  }
  else {
    if (mode != 3) {
      return 0xe2;
    }
    *(undefined1 *)(packet + 1) = 0x27;
    rsp_size = 4;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00437200_atNonce ===== */
/* ===== UNIT BEGIN 00437280_atPause BYTES=452 SHA256=de2102db1da8a505110cbe28b5994483e31ea62597cd03f4603cbd6e733523a3 ===== */
/* 00437280 atPause */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_pause_opcode 1 /* Pause command opcode */

undefined4 atPause(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_pause_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00437280_atPause ===== */
/* ===== UNIT BEGIN 004372d0_atPrivWrite BYTES=478 SHA256=ec91cc76bd4880820ae998aa22ff43bccda9f426e8eca2459bb997eae09a1e19 ===== */
/* 004372d0 atPrivWrite */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_privwrite_opcode 0x46 /* PrivWrite command opcode */

undefined4 atPrivWrite(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_privwrite_opcode;
  *(undefined1 *)(packet + 1) = 0x4b;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004372d0_atPrivWrite ===== */
/* ===== UNIT BEGIN 00437320_atRandom BYTES=463 SHA256=d88a45350c335cc43bacb31d486ccbfb5a4fe44883447a141ab1228473a91c2f ===== */
/* 00437320 atRandom */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_random_opcode 0x1b /* Random command opcode */

undefined4 atRandom(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_random_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x23;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00437320_atRandom ===== */
/* ===== UNIT BEGIN 00437370_atRead BYTES=574 SHA256=582df6ef7bc6dd5e0ccec538027688dc445eaa6be388d492b46198777f902721 ===== */
/* 00437370 atRead */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_read_opcode 2 /* Read command opcode */

undefined4 atRead(int packet)

{
  undefined2 rsp_size;
  
  *(undefined1 *)(packet + 2) = k_atca_read_opcode;
  *(undefined1 *)(packet + 1) = 7;
  if (*(char *)(packet + 3) < '\0') {
    rsp_size = 0x23;
  }
  else {
    rsp_size = 7;
  }
  *(undefined2 *)(packet + 0x8a) = rsp_size;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 00437370_atRead ===== */
/* ===== UNIT BEGIN 004373d0_atSHA BYTES=983 SHA256=f7c18eb14ed2e62bcd3e8ee8dbeb1da92d806c44cbb4bfa9f0dcdf101b2e9fb8 ===== */
/* 004373d0 atSHA */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sha_opcode 0x47 /* SHA command opcode */

undefined4 atSHA(int packet)

{
  ushort data_len;
  uint mode_bit;
  char count;
  
  data_len = *(ushort *)(packet + 4);
  if (0x40 < data_len) {
    return 0xe2;
  }
  *(undefined1 *)(packet + 2) = k_atca_sha_opcode;
  if (5 < *(byte *)(packet + 3)) {
    return 0xe2;
  }
  mode_bit = 1 << (*(byte *)(packet + 3) & 0x1f);
  if ((mode_bit & 0x24) == 0) {
    if ((mode_bit & 0x19) != 0) {
      *(undefined2 *)(packet + 0x8a) = 4;
      count = '\a';
      goto LAB_00437450;
    }
    if ((mode_bit & 2) == 0) {
      return 0xe2;
    }
    *(undefined2 *)(packet + 0x8a) = 0x23;
  }
  else {
    *(undefined2 *)(packet + 0x8a) = 0x23;
  }
  count = (char)data_len + '\a';
LAB_00437450:
  *(char *)(packet + 1) = count;
  *(ushort *)(packet + 4) = data_len >> 8 | data_len << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004373d0_atSHA ===== */
/* ===== UNIT BEGIN 0043747c_atSign BYTES=453 SHA256=ada170e3740e03e7cbc074fed8cc325d3e77d6d0013b4539b0f3e8ad99eef151 ===== */
/* 0043747c atSign */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_sign_opcode 0x41 /* Sign command opcode */

undefined4 atSign(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_sign_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 0x43;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 0043747c_atSign ===== */
/* ===== UNIT BEGIN 004374cc_atUpdateExtra BYTES=485 SHA256=e06489c51b79ef02ad8bb38cba5327222c9700050369087b290f225a109985ee ===== */
/* 004374cc atUpdateExtra */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_updateextra_opcode 0x20 /* UpdateExtra command opcode */

undefined4 atUpdateExtra(int packet)

{
  *(undefined1 *)(packet + 2) = k_atca_updateextra_opcode;
  *(undefined1 *)(packet + 1) = 7;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004374cc_atUpdateExtra ===== */
/* ===== UNIT BEGIN 0043751c_atVerify BYTES=696 SHA256=b640bc35d699e8498bd160d129b8606023e28cd4015626e3d7185e556942df3c ===== */
/* 0043751c atVerify */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_verify_opcode 0x45 /* Verify command opcode */

undefined4 atVerify(int packet)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_verify_opcode;
  switch(*(undefined1 *)(packet + 3)) {
  case 0:
    count = 0x47;
    break;
  case 1:
  case 2:
    count = 0x87;
    break;
  case 3:
  case 7:
    count = 0x5a;
    break;
  default:
    return 0xe2;
  }
  *(undefined1 *)(packet + 1) = count;
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 0043751c_atVerify ===== */
/* ===== UNIT BEGIN 004375b4_atWrite BYTES=706 SHA256=d8f40cd473c0bf01f7e2e3c6ef7817e2ca5ba7576ea089b9eb2b35aca2502067 ===== */
/* 004375b4 atWrite */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_write_opcode 0x12 /* Write command opcode */

undefined4 atWrite(int packet,char has_mac)

{
  undefined1 count;
  
  *(undefined1 *)(packet + 2) = k_atca_write_opcode;
  *(undefined1 *)(packet + 1) = 7;
  if (*(char *)(packet + 3) < '\0') {
    count = 0x27;
  }
  else {
    count = 0xb;
  }
  *(undefined1 *)(packet + 1) = count;
  if (has_mac != '\0') {
    *(char *)(packet + 1) = *(char *)(packet + 1) + ' ';
  }
  *(undefined2 *)(packet + 0x8a) = 4;
  *(ushort *)(packet + 4) = *(ushort *)(packet + 4) >> 8 | *(ushort *)(packet + 4) << 8;
  atCalcCrc(packet);
  return 0;
}



/* ===== UNIT END 004375b4_atWrite ===== */
/* ===== UNIT BEGIN 00437634_atCheckCrc BYTES=601 SHA256=6110341f1c7287dea1be61a5821450986b7aea7162d0b44c75bb7f9e2c1a33d3 ===== */
/* 00437634 atCheckCrc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

byte atCheckCrc(byte *packet)

{
  byte status;
  uint data_len;
  unsigned char __pad16[16]; unsigned char __frame[246];
#define crc_byte0 (*( byte * )( __frame + 0 ))
#define crc_byte1 (*( byte * )( __frame + 1 ))

  status = 0xe2;
  if (1 < *packet) {
    data_len = (uint)(byte)(*packet - 2);
    atCRC(data_len,packet,&crc_byte0);
    status = 0xe5;
    if (crc_byte0 == packet[data_len]) {
      status = -(crc_byte1 != (packet + data_len)[1]) & 0xe5;
    }
  }
  return status;
}



/* ===== UNIT END 00437634_atCheckCrc ===== */
/* ===== UNIT BEGIN 004376b8_isATCAError BYTES=989 SHA256=fc06f3c38e61eb63810529dd8b4a2c7370232a85c172d5164a110e1464d7fe49 ===== */
/* 004376b8 isATCAError */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 isATCAError(char *rsp_packet)

{
  byte device_status;
  int cmp_result;
  undefined4 atca_status;
  byte expected_status;
  undefined1 ok_header [8];
  
  memcpy(ok_header,&k_atca_ok_resp_header,4);
  cmp_result = memcmp(rsp_packet,ok_header,4);
  atca_status = 0;
  if ((cmp_result != 0) && (*rsp_packet == '\x04')) {
    device_status = rsp_packet[1];
    if (device_status == 0xf) {
      atca_status = 0xf4;
    }
    else {
      if (device_status < 0x10) {
        if (device_status == 1) {
          return 0xd1;
        }
        atca_status = 0xd2;
        expected_status = 3;
      }
      else {
        if (device_status == 0x11) {
          return 0xf3;
        }
        atca_status = 0xd4;
        expected_status = 0xff;
      }
      if (device_status != expected_status) {
        atca_status = 0xe1;
      }
    }
  }
  return atca_status;
}



/* ===== UNIT END 004376b8_isATCAError ===== */
/* ===== UNIT BEGIN 00439080_atsend BYTES=227 SHA256=d19ad8f27384c777bd82ac0744471eb56a0630b85c515ae1ede73e0befd514dc ===== */
/* 00439080 atsend */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atsend(undefined1 *packet,char count)

{
  *packet = 3;
  ATSHA_ISendNBytes(packet,count + '\x01');
  return;
}



/* ===== UNIT END 00439080_atsend ===== */
/* ===== UNIT BEGIN 00439094_atreceive BYTES=397 SHA256=d4395a0bd434fc4bcebb29d5da23e89e54ebd8dbd8eb82eed290c62b0ef38a12 ===== */
/* 00439094 atreceive */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atreceive(void *buf,uint length)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
  }
  else {
    read(dev_fd,buf,length & 0xffff);
    close(dev_fd);
  }
  return 0;
}



/* ===== UNIT END 00439094_atreceive ===== */
/* ===== UNIT BEGIN 0043909c_atwake BYTES=802 SHA256=56b2cd37ac0abd8350964fa2cf1f1053fe4a79878a013e03042d964048cd80a3 ===== */
/* 0043909c atwake */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atwake(void)

{
  int status;
  int cmp_result;
  undefined1 wake_token [4];
  unsigned char __pad16[16]; unsigned char __frame[19];
#define rsp_byte0 (*( undefined1 * )( __frame + 0 ))
#define rsp_byte1 (*( undefined1 * )( __frame + 1 ))
#define rsp_byte2 (*( undefined1 * )( __frame + 2 ))
#define rsp_byte3 (*( undefined1 * )( __frame + 3 ))

  rsp_byte0 = 0;
  rsp_byte1 = 0;
  rsp_byte2 = 0;
  rsp_byte3 = 0;
  memcpy(wake_token,&k_atca_wake_resp_token,4);
  ATSHA_i2c_send_wake_token();
  atca_delay_ms(3);
  status = ATSHA_IRcvNBytes(&rsp_byte0,4);
  if ((status == 0) && (cmp_result = memcmp(&rsp_byte0,wake_token,4), cmp_result != 0)) {
    status = 0xd0;
  }
  return status;
}



/* ===== UNIT END 0043909c_atwake ===== */
/* ===== UNIT BEGIN 00439120_atidle BYTES=466 SHA256=0bb816ebdce1a132a01db5897f9216b89213541dae65562c6c99a794d185c925 ===== */
/* 00439120 atidle */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atidle(void)

{
  unsigned char __pad16[16]; unsigned char __frame[24];
#define idle_cmd (*( undefined1 (*)[8] )( __frame + 0 ))
#define send_status (*( undefined4 * )( __frame + 8 ))
#define send_status (*( ret_t * )( __frame + 8 ))

  idle_cmd[0] = 2;
  send_status = ATSHA_ISendNBytes(idle_cmd,1);
  atca_delay_ms(1);
  return send_status;
}



/* ===== UNIT END 00439120_atidle ===== */
/* ===== UNIT BEGIN 00439158_atsleep BYTES=471 SHA256=3522a5a9839bfa275ca52fedbca5c04990bed52ffb7511dadb4d337fb46b2e24 ===== */
/* 00439158 atsleep */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atsleep(void)

{
  unsigned char __pad16[16]; unsigned char __frame[24];
#define sleep_cmd (*( undefined1 (*)[8] )( __frame + 0 ))
#define send_status (*( undefined4 * )( __frame + 8 ))
#define send_status (*( ret_t * )( __frame + 8 ))

  sleep_cmd[0] = 1;
  send_status = ATSHA_ISendNBytes(sleep_cmd,1);
  atca_delay_ms(1);
  return send_status;
}



/* ===== UNIT END 00439158_atsleep ===== */
/* ===== UNIT BEGIN 0043929c_TEST_ASSERT_EQUAL BYTES=203 SHA256=8bee88f5002e4f0792c74b4b8d6c18163e1f8f2b6852d05ee5d3622ccd545297 ===== */
/* 0043929c TEST_ASSERT_EQUAL */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

bool TEST_ASSERT_EQUAL(int actual,int expected)

{
  return actual == expected;
}



/* ===== UNIT END 0043929c_TEST_ASSERT_EQUAL ===== */
/* ===== UNIT BEGIN 004394c0_atca_delay_ms BYTES=204 SHA256=55b6069ed29a5df3837c098d21e73df3e4310c05aabadcb8743173ee6548fd57 ===== */
/* 004394c0 atca_delay_ms */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atca_delay_ms(uint delay_ms)

{
  usleep((delay_ms & 0xffff) * 1000);
  return;
}



/* ===== UNIT END 004394c0_atca_delay_ms ===== */
/* ===== UNIT BEGIN 004394e0_lib_ir_recv_start BYTES=406 SHA256=c81cb6a8899019117583b782bee7ac9595e0420acf172cbea0bc3823acbdcb4c ===== */
/* 004394e0 lib_ir_recv_start */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 lib_ir_recv_start(void)

{
  undefined4 status;
  
  if (g_lib_ir_fd == -1) {
    printf("###open %s ERROR###\n",&k_lib_ir_dev_path);
    perror("###open###");
    status = 0xffffffff;
  }
  else {
    status = 0;
    ioctl(g_lib_ir_fd,0x20005300,0);
  }
  return status;
}



/* ===== UNIT END 004394e0_lib_ir_recv_start ===== */
/* ===== UNIT BEGIN 00439550_lib_ir_recv_stop BYTES=404 SHA256=6aa021aaf48d82fca9f42e06301a3e5210673fcfbabcc78c9129cc4da7b231c3 ===== */
/* 00439550 lib_ir_recv_stop */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 lib_ir_recv_stop(void)

{
  undefined4 status;
  
  if (g_lib_ir_fd == -1) {
    printf("###open %s ERROR###\n",&k_lib_ir_dev_path);
    perror("###open###");
    status = 0xffffffff;
  }
  else {
    status = 0;
    ioctl(g_lib_ir_fd,0x20005301,0);
  }
  return status;
}



/* ===== UNIT END 00439550_lib_ir_recv_stop ===== */
/* ===== UNIT BEGIN 004395c0_lib_ir_init BYTES=514 SHA256=26676b40a46c1ffc9b6257a25b29c670a31aa6f93679e0a8eea761993a113c37 ===== */
/* 004395c0 lib_ir_init */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 lib_ir_init(void)

{
  undefined4 status;
  
  g_lib_ir_fd = 0xffffffff;
  strcpy(&k_lib_ir_dev_path,"/dev/rm_gpio_ir");
  g_lib_ir_fd = open(&k_lib_ir_dev_path,2);
  if (g_lib_ir_fd == -1) {
    printf("###open %s ERROR###\n",&k_lib_ir_dev_path);
    perror("###open###");
    status = 0xffffffff;
  }
  else {
    status = 0;
    ioctl(g_lib_ir_fd,0x20005300,0);
  }
  return status;
}



/* ===== UNIT END 004395c0_lib_ir_init ===== */
/* ===== UNIT BEGIN 0043966c_lib_ir_read BYTES=307 SHA256=1b31e014f02f63b797b4a8c947d59c30557a1bb6638506029fbdc5be37b31c0d ===== */
/* 0043966c lib_ir_read */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

ssize_t lib_ir_read(void *buf)

{
  ssize_t read_len;
  
  if (buf == (void *)0x0) {
    puts("pointer is null");
    return -1;
  }
  read_len = read(g_lib_ir_fd,buf,8);
  return read_len;
}



/* ===== UNIT END 0043966c_lib_ir_read ===== */
/* ===== UNIT BEGIN 00439f08_set_country_code BYTES=789 SHA256=7cf554d7bb0562ad357eba2a73526a585571f19a0e8a325f537926fc757aa641 ===== */
/* 00439f08 set_country_code */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int set_country_code(int country_code,char persist)

{
  int cmd_result;
  char cmd_buf [64];
  char val_buf [64];
  
  if (persist == '\0') {
    memset(cmd_buf,0,0x40);
    sprintf(cmd_buf,"echo %d > /etc/robomaster/config/country_code",country_code);
    fix_system(cmd_buf);
  }
  else {
    memset(cmd_buf,0,0x40);
    sprintf(cmd_buf,"fw_setenv country_code %d",country_code);
    fix_system(cmd_buf);
    cmd_result = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",val_buf,
                             0x40,1);
    country_code = 0;
    if (cmd_result != 0) {
      country_code = atoi(val_buf);
    }
  }
  return country_code;
}



/* ===== UNIT END 00439f08_set_country_code ===== */
/* ===== UNIT BEGIN 00439fbc_get_country_code BYTES=457 SHA256=6282547976d1aa8d1ab4fb246c8de913675a1b433cfcc5ec9aecb6a4a504cbea ===== */
/* 00439fbc get_country_code */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int get_country_code(void)

{
  int cmd_result;
  int country_code;
  char val_buf [68];
  
  cmd_result = get_popen_result("fw_printenv | grep country_code | awk -F = \'{print $2}\'",val_buf,
                           0x40,1);
  country_code = 0;
  if (cmd_result != 0) {
    country_code = atoi(val_buf);
  }
  return country_code;
}



/* ===== UNIT END 00439fbc_get_country_code ===== */
/* ===== UNIT BEGIN 0043a000_get_rootfs_version BYTES=544 SHA256=d1510a0bc3d73fa07c7ff20eafd4cdd54925da5d4fa1af67d048099614af9d6a ===== */
/* 0043a000 get_rootfs_version */
/* Renamed: param_1 -> version_out, param_2 -> version_len, iVar1 -> popen_result, acStack_30 -> version_buf */

int get_rootfs_version(char *version_out,size_t version_len)

{
  int popen_result;
  char version_buf [32];
  
  memset(version_buf,0,0x20);
  popen_result = get_popen_result("fw_printenv | grep firmware_version | awk -F = \'{print $2}\'",
                           version_buf,0x20,1);
  if (popen_result != 0) {
    strncpy(version_out,version_buf,version_len);
  }
  return popen_result;
}



/* ===== UNIT END 0043a000_get_rootfs_version ===== */
/* ===== UNIT BEGIN 0043a770_get_crc8 BYTES=242 SHA256=b5fd53a0e420ddbc7e9453a3fd8a6d2051dd53b8f82173794f514267c5afc86f ===== */
/* 0043a770 get_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, bVar1 -> more */

void get_crc8(int data,int len)

{
  bool more;
  
  len = data + len;
  do {
    more = data != len;
    data = data + 1;
  } while (more);
  return;
}



/* ===== UNIT END 0043a770_get_crc8 ===== */
/* ===== UNIT BEGIN 0043a85c_get_crc16 BYTES=436 SHA256=4e0dad4346f8b45ec2a6d97d8d0b5dac78613f2cfca8fe36a567c0349d1ae273 ===== */
/* 0043a85c get_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, pbVar1 -> p */

uint get_crc16(byte *data,int len,uint crc_init)

{
  byte *p;
  
  crc_init = crc_init & 0xffff;
  if (data == (byte *)0x0) {
    return 0xffff;
  }
  p = data;
  while (p != data + len) {
    crc_init = (uint)*(ushort *)(&k_crc16_table + ((*p ^ crc_init) & 0xff) * 2) ^ crc_init >> 8;
    p = p + 1;
  }
  return crc_init;
}



/* ===== UNIT END 0043a85c_get_crc16 ===== */
/* ===== UNIT BEGIN 0043b808_compare_array BYTES=321 SHA256=61c43514cfd14b7571c0c0e285bef2ed865bb9dd466560db4ee6fc9e500d151d ===== */
/* 0043b808 compare_array */
/* Renamed: param_1 -> a, param_2 -> b, param_3 -> len, iVar1 -> i */

undefined4 compare_array(int a,int b,int len)

{
  int i;
  
  i = 0;
  while( true ) {
    if (i == len) {
      return 0x15;
    }
    if (*(char *)(a + i) != *(char *)(b + i)) break;
    i = i + 1;
  }
  return 0;
}



/* ===== UNIT END 0043b808_compare_array ===== */
/* ===== UNIT BEGIN 0043d1c8_fifo_destory BYTES=785 SHA256=1f3eb0929dd9ae31d1f694497e95b1dc6b9cb882bf49a436b019ea8c19ad97b4 ===== */
/* 0043d1c8 fifo_destory */
/* Renamed: param_1 -> p_fifo */

void fifo_destory(int_u *p_fifo)

{
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2e5);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*p_fifo == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2e6);
  }
  if ((void *)*p_fifo != (void *)0x0) {
    free((void *)*p_fifo);
    free(p_fifo);
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d1c8_fifo_destory ===== */
/* ===== UNIT BEGIN 0043d254_fifo_init BYTES=1710 SHA256=68692de26179607fbda940f9fe391b5cc92e40ab674f092b9ab315d1955219e1 ===== */
/* 0043d254 fifo_init */
/* Renamed: param_1 -> p_fifo, param_2 -> buf, param_3 -> item_size, param_4 -> capacity, iVar1 -> item_size_i */

undefined4 fifo_init(int_u *p_fifo,int buf,char item_size,int capacity)

{
  int item_size_i;
  
  item_size_i = (int)item_size;
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x300);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (buf == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x301);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (item_size_i == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x302);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (capacity != 0) {
    *p_fifo = buf;
    p_fifo[5] = buf;
    p_fifo[6] = buf;
    p_fifo[2] = capacity;
    p_fifo[3] = 0;
    p_fifo[4] = item_size_i;
    p_fifo[1] = buf + item_size_i * capacity + -1;
    pthread_mutex_init((pthread_mutex_t *)(p_fifo + 7),(pthread_mutexattr_t *)0x0);
    return 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x303);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d254_fifo_init ===== */
/* ===== UNIT BEGIN 0043d344_fifo_create BYTES=1165 SHA256=2e759591003b4a1c0fad63d5667dd1249c9656f409ad4a81ef0e5195d7d60592 ===== */
/* 0043d344 fifo_create */
/* Renamed: param_1 -> item_size, param_2 -> capacity, __ptr -> p_fifo, pvVar1 -> buf, iVar2 -> item_size_i */

void * fifo_create(char item_size,int capacity)

{
  void *p_fifo;
  void *buf;
  int item_size_i;
  
  item_size_i = (int)item_size;
  if (item_size_i == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,700);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (capacity == 0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x2bd);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  p_fifo = malloc(0x34);
  if (p_fifo == (void *)0x0) {
    p_fifo = (void *)0x0;
  }
  else {
    buf = malloc(item_size_i * capacity);
    if (buf == (void *)0x0) {
      free(p_fifo);
      p_fifo = (void *)0x0;
    }
    else {
      fifo_init(p_fifo,buf,item_size_i,capacity);
    }
  }
  return p_fifo;
}



/* ===== UNIT END 0043d344_fifo_create ===== */
/* ===== UNIT BEGIN 0043d418_fifo_put BYTES=1361 SHA256=328cdefefe7e55738ce76cc8357188ce5c556978aaf185316b234cbf98a4628d ===== */
/* 0043d418 fifo_put */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_put(undefined4 *p_fifo,void *p_item)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x321);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x322);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 7);
  if (p_fifo[2] == 0) {
    rc = 0xffffffff;
  }
  else {
    pthread_mutex_lock(mutex);
    if (p_fifo[2] == 0) {
      pthread_mutex_unlock(mutex);
      rc = 0xffffffff;
    }
    else {
      if ((uint)p_fifo[1] < (uint)p_fifo[6]) {
        p_fifo[6] = *p_fifo;
      }
      memcpy((void *)p_fifo[6],p_item,p_fifo[4]);
      p_fifo[6] = p_fifo[6] + p_fifo[4];
      p_fifo[2] = p_fifo[2] + -1;
      p_fifo[3] = p_fifo[3] + 1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}



/* ===== UNIT END 0043d418_fifo_put ===== */
/* ===== UNIT BEGIN 0043d540_fifo_get BYTES=1377 SHA256=4363c991e6b89a02ac3675486a97151f756b53c884ae490c503cb91a56b4fb0f ===== */
/* 0043d540 fifo_get */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item_out, uVar1 -> rc, __mutex -> mutex */

undefined4 fifo_get(undefined4 *p_fifo,void *p_item_out)

{
  undefined4 rc;
  pthread_mutex_t *mutex;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x34e);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x34f);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  mutex = (pthread_mutex_t *)(p_fifo + 7);
  if (p_fifo[3] == 0) {
    rc = 0xffffffff;
  }
  else {
    pthread_mutex_lock(mutex);
    if (p_fifo[3] == 0) {
      pthread_mutex_unlock(mutex);
      rc = 0xffffffff;
    }
    else {
      if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
        p_fifo[5] = *p_fifo;
      }
      memcpy(p_item_out,(void *)p_fifo[5],p_fifo[4]);
      p_fifo[5] = p_fifo[5] + p_fifo[4];
      p_fifo[2] = p_fifo[2] + 1;
      p_fifo[3] = p_fifo[3] + -1;
      pthread_mutex_unlock(mutex);
      rc = 0;
    }
  }
  return rc;
}



/* ===== UNIT END 0043d540_fifo_get ===== */
/* ===== UNIT BEGIN 0043d66c_fifo_get_noprotect BYTES=1106 SHA256=413b68e5d3c7811f0816efa8f8f82db001d4ac71db92c8e4125d7ba0c17c4c66 ===== */
/* 0043d66c fifo_get_noprotect */
/* Renamed: param_1 -> p_fifo, param_2 -> p_item_out, uVar1 -> rc */

undefined4 fifo_get_noprotect(undefined4 *p_fifo,void *p_item_out)

{
  undefined4 rc;
  
  if (p_fifo == (undefined4 *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37c);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x37d);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  rc = 0xffffffff;
  if (p_fifo[3] != 0) {
    if ((uint)p_fifo[1] < (uint)p_fifo[5]) {
      p_fifo[5] = *p_fifo;
    }
    memcpy(p_item_out,(void *)p_fifo[5],p_fifo[4]);
    p_fifo[5] = p_fifo[5] + p_fifo[4];
    p_fifo[2] = p_fifo[2] + 1;
    p_fifo[3] = p_fifo[3] + -1;
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 0043d66c_fifo_get_noprotect ===== */
/* ===== UNIT BEGIN 0043d754_fifo_pre_read BYTES=1142 SHA256=1f997153c997d1188c31d5aebcd323bd546fe5a5743c49665717d2427590e365 ===== */
/* 0043d754 fifo_pre_read */
/* Renamed: param_1 -> p_fifo, param_2 -> index, param_3 -> p_item_out, uVar1 -> rc, __src -> p_src */

undefined4 fifo_pre_read(int_u *p_fifo,char index,void *p_item_out)

{
  undefined4 rc;
  void *p_src;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a3);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (p_item_out == (void *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x3a4);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((int)index < p_fifo[3]) {
    for (p_src = (void *)(p_fifo[5] + p_fifo[4] * (int)index); (void *)p_fifo[1] < p_src;
        p_src = (void *)((int)p_src + *p_fifo + (-1 - p_fifo[1]))) {
    }
    memcpy(p_item_out,p_src,p_fifo[4]);
    rc = 0;
  }
  else {
    rc = 0xffffffff;
  }
  return rc;
}



/* ===== UNIT END 0043d754_fifo_pre_read ===== */
/* ===== UNIT BEGIN 0043d828_fifo_is_empty BYTES=420 SHA256=8c8e868ff8f94cf4cff570fc01a2c80d6851f05ec5f5ce0a09d254a0a465a62f ===== */
/* 0043d828 fifo_is_empty */
/* Renamed: param_1 -> p_fifo */

bool fifo_is_empty(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 0xc) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x3c5);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d828_fifo_is_empty ===== */
/* ===== UNIT BEGIN 0043d860_fifo_is_full BYTES=416 SHA256=6c6fd76a3a927f3a86c2d7d09a3fd989c10f80e6e246990257c10e88d72ca69c ===== */
/* 0043d860 fifo_is_full */
/* Renamed: param_1 -> p_fifo */

bool fifo_is_full(int p_fifo)

{
  if (p_fifo != 0) {
    return *(int_u *)(p_fifo + 8) == 0;
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x3d7);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d860_fifo_is_full ===== */
/* ===== UNIT BEGIN 0043d898_fifo_used BYTES=417 SHA256=7fac9e52ae2b3bac0e049c48edfceeeb5f084699e1974a9b323a1ae9d00aef19 ===== */
/* 0043d898 fifo_used */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_used(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 0xc);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,1000);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d898_fifo_used ===== */
/* ===== UNIT BEGIN 0043d8d0_fifo_free BYTES=416 SHA256=a9f399ff78328bce752ee11e39886af925bb1ef94efc4280b1a4760fa826ae32 ===== */
/* 0043d8d0 fifo_free */
/* Renamed: param_1 -> p_fifo */

undefined4 fifo_free(int p_fifo)

{
  if (p_fifo != 0) {
    return *(undefined4 *)(p_fifo + 8);
  }
  printf("[assert]: %s, %d",
         "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
         ,0x3f9);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ===== UNIT END 0043d8d0_fifo_free ===== */
/* ===== UNIT BEGIN 0043d908_fifo_flush BYTES=723 SHA256=f27e76c68361146a3a95c37cce1b2b1c30947ecca387ea2ea7776467061abf13 ===== */
/* 0043d908 fifo_flush */
/* Renamed: param_1 -> p_fifo, iVar1 -> base */

undefined4 fifo_flush(int_u *p_fifo)

{
  int base;
  
  if (p_fifo == (int_u *)0x0) {
    printf("[assert]: %s, %d",
           "/var/lib/jenkins/workspace/FQ1702-DB-MC-Linux/src/protocol_v1/robomaster_protocol/support/fifo.c"
           ,0x40a);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  pthread_mutex_lock((pthread_mutex_t *)(p_fifo + 7));
  base = *p_fifo;
  if (p_fifo[4] == 0) {
    trap(0x1c00);
  }
  p_fifo[3] = 0;
  p_fifo[5] = base;
  p_fifo[6] = base;
  p_fifo[2] = (p_fifo[1] - base) / p_fifo[4];
  pthread_mutex_unlock((pthread_mutex_t *)(p_fifo + 7));
  return 0;
}



/* ===== UNIT END 0043d908_fifo_flush ===== */
