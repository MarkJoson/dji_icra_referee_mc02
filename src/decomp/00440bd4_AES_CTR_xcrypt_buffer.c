/* 00440bd4 AES_CTR_xcrypt_buffer */

#define k_aes_block_size 0x10 /* AES block length in bytes */
#define k_aes_ctx_iv_off 0xb0 /* AES context IV offset in bytes */
#define k_aes_xtime_coeff (-0x1b) /* AES GF(2^8) reduction term for xtime */

void AES_CTR_xcrypt_buffer(int ctx,int out,int in,int len)

{
  byte tmp_b0;
  byte tmp_b1;
  byte tmp_b2;
  byte tmp_b3;
  byte tmp_b4;
  byte tmp_b5;
  int ks_idx;
  byte *p_col;
  byte *p_col_next;
  int round;
  int next_round;
  byte *p_byte;
  int inout_idx;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define aes_block (*( byte (*)[16] )( __frame + 0 ))
#define p_col_end (*( undefined4 * )( __frame + 16 ))
#define saved_ks_idx (*( int_u * )( __frame + 24 ))

  byte *p_mix_end;

  /* CTR mode: AES-encrypt the 16-byte counter block, XOR it into the stream, then increment the counter. */
  ks_idx = k_aes_block_size;
  inout_idx = 0;
  p_mix_end = (byte *)((int)&p_col_end + 2);
  do {
    if (inout_idx == len) {
      return;
    }
    if (ks_idx == k_aes_block_size) {
      memcpy(aes_block,(void *)(ctx + k_aes_ctx_iv_off),k_aes_block_size);
      aes_add_round_key(0,aes_block,ctx);
      p_col_end = aes_block + 4;
      ks_idx = k_aes_block_size;
      round = 1;
      do {
        p_col = aes_block;
        next_round = 0;
        do {
          do {
            p_byte = p_col + next_round;
            next_round = next_round + 4;
            *p_byte = (&k_aes_sbox)[*p_byte];
            tmp_b5 = aes_block[0xd];
            tmp_b4 = aes_block[7];
            tmp_b3 = aes_block[6];
            tmp_b2 = aes_block[3];
            tmp_b1 = aes_block[2];
            tmp_b0 = aes_block[1];
          } while (next_round != ks_idx);
          p_col = p_col + 1;
          next_round = 0;
        } while (p_col != p_col_end);
        aes_block[1] = aes_block[5];
        aes_block[5] = aes_block[9];
        aes_block[0xd] = tmp_b0;
        aes_block[9] = tmp_b5;
        aes_block[2] = aes_block[10];
        aes_block[10] = tmp_b1;
        aes_block[6] = aes_block[0xe];
        aes_block[0xe] = tmp_b3;
        aes_block[3] = aes_block[0xf];
        aes_block[0xf] = aes_block[0xb];
        aes_block[7] = tmp_b2;
        aes_block[0xb] = tmp_b4;
        p_col = aes_block + 2;
        do {
          p_byte = p_mix_end;
          tmp_b0 = p_col[-2];
          tmp_b1 = tmp_b0 ^ p_col[-1];
          tmp_b2 = tmp_b1 ^ p_col[1] ^ *p_col;
          p_col_next = p_col + 4;
          p_col[-2] = tmp_b2 ^ tmp_b0 ^ ((char)tmp_b1 >> 7) * k_aes_xtime_coeff ^ tmp_b1 << 1;
          tmp_b1 = p_col[-1] ^ *p_col;
          p_col[-1] = tmp_b2 ^ p_col[-1] ^ ((char)tmp_b1 >> 7) * k_aes_xtime_coeff ^ tmp_b1 << 1;
          tmp_b1 = *p_col ^ p_col[1];
          *p_col = tmp_b2 ^ *p_col ^ ((char)tmp_b1 >> 7) * k_aes_xtime_coeff ^ tmp_b1 << 1;
          tmp_b0 = p_col[1] ^ tmp_b0;
          p_col[1] = tmp_b2 ^ p_col[1] ^ ((char)tmp_b0 >> 7) * k_aes_xtime_coeff ^ tmp_b0 << 1;
          p_col = p_col_next;
        } while (p_col_next != p_byte);
        next_round = round + 1;
        saved_ks_idx = ks_idx;
        aes_add_round_key(round,aes_block,ctx);
        ks_idx = saved_ks_idx;
        round = next_round;
      } while (next_round != 10);
      p_col = aes_block;
      ks_idx = 0;
      do {
        do {
          p_byte = p_col + ks_idx;
          ks_idx = ks_idx + 4;
          *p_byte = (&k_aes_sbox)[*p_byte];
          tmp_b5 = aes_block[0xd];
          tmp_b4 = aes_block[7];
          tmp_b3 = aes_block[6];
          tmp_b2 = aes_block[3];
          tmp_b1 = aes_block[2];
          tmp_b0 = aes_block[1];
        } while (ks_idx != k_aes_block_size);
        p_col = p_col + 1;
        ks_idx = 0;
      } while (p_col != aes_block + 4);
      aes_block[1] = aes_block[5];
      aes_block[5] = aes_block[9];
      aes_block[0xd] = tmp_b0;
      aes_block[9] = tmp_b5;
      aes_block[2] = aes_block[10];
      aes_block[10] = tmp_b1;
      aes_block[6] = aes_block[0xe];
      aes_block[0xe] = tmp_b3;
      aes_block[3] = aes_block[0xf];
      aes_block[0xf] = aes_block[0xb];
      aes_block[7] = tmp_b2;
      aes_block[0xb] = tmp_b4;
      aes_add_round_key(10,aes_block,ctx);
      ks_idx = 0xf;
      do {
        round = ctx + ks_idx;
        if (*(char *)(round + k_aes_ctx_iv_off) != -1) {
          *(char *)(round + k_aes_ctx_iv_off) = *(char *)(round + k_aes_ctx_iv_off) + '\x01';
          break;
        }
        ks_idx = ks_idx + -1;
        *(undefined1 *)(round + k_aes_ctx_iv_off) = 0;
      } while (ks_idx != -1);
      ks_idx = 0;
    }
    *(byte *)(out + inout_idx) = aes_block[ks_idx] ^ *(byte *)(in + inout_idx);
    inout_idx = inout_idx + 1;
    ks_idx = ks_idx + 1;
  } while( true );
}


