/* 00442174 HOST_ENDIAN_FLOAT */

uint HOST_ENDIAN_FLOAT(uint value)

{
  /* Byte-swap a 32-bit float bit pattern between host and big-endian order. */
  return value << 0x18 | (value >> 8 & 0xff) << 0x10 | value >> 8 & 0xff00 | value >> 0x18;
}


