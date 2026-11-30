/* 004389e0 atcah_decrypt */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_decrypt(int_u *decrypt_params)

{
  int tempkey;
  byte *data_ptr;
  byte *tempkey_byte_ptr;
  
  if ((*decrypt_params == 0) || (tempkey = decrypt_params[1], tempkey == 0)) {
    return 0xe2;
  }
  if ((*(uint *)(tempkey + 0x20) & 0xd800000) != 0x4800000) {
    *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
    return 0xf4;
  }
  tempkey = 0;
  do {
    data_ptr = (byte *)(*decrypt_params + tempkey);
    tempkey_byte_ptr = (byte *)(decrypt_params[1] + tempkey);
    tempkey = tempkey + 1;
    *data_ptr = *data_ptr ^ *tempkey_byte_ptr;
  } while (tempkey != 0x20);
  *(ushort *)(decrypt_params[1] + 0x20) = *(ushort *)(decrypt_params[1] + 0x20) & 0xff7f;
  return 0;
}


