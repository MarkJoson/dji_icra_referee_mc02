/* 00440a40 aes_key_expansion (was FUN_00440a40) */

#define k_aes128_schedule_words 0x2c /* AES-128 expanded key words (44) */
void aes_key_expansion(undefined1 *round_keys,undefined1 *key) __asm__("FUN_00440a40");
void aes_key_expansion(undefined1 *round_keys,undefined1 *key)

{
  int copy_idx;
  uint word_idx;
  undefined1 *p_byte;
  byte *p_prev_word;
  byte b_word3;
  byte b_word2;
  uint prev_b1;
  byte b_word1;
  byte b_word0;
  
  /* Copy the 16-byte key, then expand to 44 schedule words. */
  copy_idx = 0;
  p_byte = round_keys;
  do {
    copy_idx = copy_idx + 1;
    *p_byte = *key;
    p_byte[1] = key[1];
    p_byte[2] = key[2];
    p_byte[3] = key[3];
    p_byte = p_byte + 4;
    key = key + 4;
  } while (copy_idx != 4);
  word_idx = 4;
  p_prev_word = round_keys + 0xc;
  do {
    b_word0 = *p_prev_word;
    b_word1 = p_prev_word[1];
    prev_b1 = (uint)b_word1;
    b_word2 = p_prev_word[2];
    b_word3 = p_prev_word[3];
    if ((word_idx & 3) == 0) {
      b_word1 = (&k_aes_sbox)[b_word2];
      b_word2 = (&k_aes_sbox)[b_word3];
      b_word3 = (&k_aes_sbox)[b_word0];
      b_word0 = (&k_aes_sbox)[prev_b1] ^ (&k_aes_rcon_table)[word_idx >> 2];
    }
    word_idx = word_idx + 1;
    p_prev_word[4] = b_word0 ^ p_prev_word[-0xc];
    p_prev_word[5] = b_word1 ^ p_prev_word[-0xb];
    p_prev_word[6] = b_word2 ^ p_prev_word[-10];
    p_prev_word[7] = b_word3 ^ p_prev_word[-9];
    p_prev_word = p_prev_word + 4;
  } while (word_idx != k_aes128_schedule_words);
  return;
}


