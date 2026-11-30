/* 00438c30 atcah_config_to_sign_internal */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_config_to_sign_internal(int sign_params,int config_data)

{
  int tempkey;
  undefined1 *config_ptr;
  
  if (((sign_params == 0) || (config_data == 0)) || (tempkey = *(int_u *)(sign_params + 0x10), tempkey == 0)) {
    return 0xe2;
  }
  config_ptr = (undefined1 *)(config_data + ((*(uint *)(tempkey + 0x20) >> 0x1c) + 10) * 2);
  *(ushort *)(sign_params + 4) = CONCAT11(config_ptr[1],*config_ptr);
  config_ptr = (undefined1 *)(config_data + ((*(uint *)(tempkey + 0x20) >> 0x1c) + 0x30) * 2);
  *(ushort *)(sign_params + 6) = CONCAT11(config_ptr[1],*config_ptr);
  *(undefined1 *)(sign_params + 8) = 0;
  *(undefined1 *)(sign_params + 9) = 0;
  *(byte *)(sign_params + 10) =
       (byte)((int)(uint)CONCAT11(*(undefined1 *)(config_data + 0x59),*(undefined1 *)(config_data + 0x58))
             >> (*(uint *)(tempkey + 0x20) >> 0x1c)) & 1 ^ 1;
  return 0;
}


