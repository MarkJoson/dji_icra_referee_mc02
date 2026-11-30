/* 00440500 tea_cfb_xor_block (was FUN_00440500) */
void tea_cfb_xor_block(uint *out_words,uint *in_words,uint *keystream) __asm__("FUN_00440500");
void tea_cfb_xor_block(uint *out_words,uint *in_words,uint *keystream)

{
  uint in_word;
  
  /* Byte-swap the network-order input word and XOR the keystream in. */
  in_word = *in_words;
  *out_words = (in_word << 0x18 | in_word >> 0x18 | (in_word & 0xff0000) >> 8 | (in_word & 0xff00) << 8) ^
             *keystream;
  in_word = in_words[1];
  out_words[1] = (in_word << 0x18 | in_word >> 0x18 | (in_word & 0xff0000) >> 8 | (in_word & 0xff00) << 8) ^
               keystream[1];
  return;
}


