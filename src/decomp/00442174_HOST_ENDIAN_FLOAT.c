/* 00442174 HOST_ENDIAN_FLOAT */

uint HOST_ENDIAN_FLOAT(uint param_1)

{
  return param_1 << 0x18 | (param_1 >> 8 & 0xff) << 0x10 | param_1 >> 8 & 0xff00 | param_1 >> 0x18;
}


