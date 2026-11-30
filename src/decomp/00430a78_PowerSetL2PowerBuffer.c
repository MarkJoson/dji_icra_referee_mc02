/* 00430a78 PowerSetL2PowerBuffer */

void PowerSetL2PowerBuffer(void)

{
  uint align_off;
  uint *p_align_word;
  uint float_bits;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6168];
#define l2_payload (*( undefined1 * )( __frame + 0 ))
  undefined1 l2_float_bytes [11];
  
  l2_payload = 0;
  float_bits = HOST_ENDIAN_FLOAT();
  align_off = (uint)l2_float_bytes & 3;
  p_align_word = (uint *)(l2_float_bytes + -align_off);
  *p_align_word = *p_align_word & -1 << (4 - align_off) * 8 | float_bits >> align_off * 8;
  l2_float_bytes._3_4_ = l2_float_bytes._3_4_ & 0xffffff | float_bits << 0x18;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1808,&l2_payload,5);
  return;
}


