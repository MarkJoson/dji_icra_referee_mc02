/* 0042fc94 IR_GetCode */

void IR_GetCode(void)

{
  int iVar1;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define local_18 (*( uint * )( __frame + 0 ))
#define local_14 (*( uint (*)[2] )( __frame + 4 ))

  local_18 = DAT_004921f4 << 0x18 | DAT_004921f4 >> 0x18 | (DAT_004921f4 & 0xff0000) >> 8 |
             (DAT_004921f4 & 0xff00) << 8;
  local_14[0] = 0;
  iVar1 = verify_crc8(&local_18,4);
  if (iVar1 == 0) {
    local_14[0] = 0;
  }
  else {
    local_14[0] = DAT_004921f4 & 0xffffff;
    event_publish(&DAT_004921f8,local_14,4);
  }
  DAT_004921f0 = local_14[0];
  return;
}


