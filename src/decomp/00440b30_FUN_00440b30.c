/* 00440b30 aes_add_round_key (was FUN_00440b30) */
void aes_add_round_key(int round,int state,int round_keys) __asm__("FUN_00440b30");
void aes_add_round_key(int round,int state,int round_keys)

{
  int byte_offset;
  int byte_col;
  byte *p_state_byte;
  int key_base;
  byte *p_key_byte;
  
  /* state ^= round_keys[round]: 4x4 byte-wise XOR at 16-byte round-key stride. */
  round_keys = round_keys + round * 0x10;
  byte_offset = 0;
  key_base = round_keys;
  do {
    byte_col = 0;
    do {
      p_state_byte = (byte *)(state + byte_offset + byte_col);
      p_key_byte = (byte *)(key_base + byte_col);
      byte_col = byte_col + 1;
      *p_state_byte = *p_key_byte ^ *p_state_byte;
    } while (byte_col != 4);
    byte_offset = byte_offset + 4;
    key_base = byte_offset + round_keys;
  } while (byte_offset != 0x10);
  return;
}


