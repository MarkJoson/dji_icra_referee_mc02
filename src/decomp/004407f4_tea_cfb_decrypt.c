/* 004407f4 tea_cfb_decrypt */

#define k_tea_key_size 0x10 /* TEA key length in bytes */
#define k_tea_block_size 8 /* TEA CFB block length in bytes */

void tea_cfb_decrypt(int ctx,undefined1 *out,undefined1 *in,uint len)

{
  undefined1 *p_out;
  undefined1 *p_in;
  uint tail_len;
  uint block_idx;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define ct_word0 (*( undefined4 * )( __frame + 0 ))
#define ct_word1 (*( undefined4 * )( __frame + 4 ))
#define fb_word0 (*( undefined4 * )( __frame + 8 ))
#define fb_word1 (*( undefined4 * )( __frame + 12 ))
#define tail_word0 (*( undefined4 * )( __frame + 16 ))
#define tail_word1 (*( undefined4 * )( __frame + 20 ))

  tail_word0 = 0;
  tail_word1 = 0;
  /* fb_* holds the feedback block fed to TEA; ct_* reloads it from ciphertext. */
  fb_word0 = 0;
  fb_word1 = 0;
  ct_word0 = 0;
  ct_word1 = 0;
  if (len != 0) {
    tail_len = len & 7;
    memcpy(&fb_word0,(void *)(ctx + k_tea_key_size),k_tea_block_size);
    p_out = out;
    p_in = in;
    for (block_idx = 0; block_idx != len >> 3; block_idx = block_idx + 1) {
      tea_encrypt_block(&fb_word0,ctx);
      ct_word0 = CONCAT31(CONCAT21(CONCAT11(p_in[3],p_in[2]),p_in[1]),*p_in);
      ct_word1 = CONCAT31(CONCAT21(CONCAT11(p_in[7],p_in[6]),p_in[5]),p_in[4]);
      tea_cfb_xor_block(p_out,p_in,&fb_word0);
      fb_word0 = ct_word0;
      fb_word1 = ct_word1;
      ct_word0 = CONCAT31(CONCAT21(CONCAT11(p_out[3],p_out[2]),p_out[1]),*p_out);
      ct_word1 = CONCAT31(CONCAT21(CONCAT11(p_out[7],p_out[6]),p_out[5]),p_out[4]);
      memcpy(p_out,&ct_word0,k_tea_block_size);
      p_out = p_out + k_tea_block_size;
      p_in = p_in + k_tea_block_size;
    }
    if (tail_len != 0) {
      memcpy(&tail_word0,in + block_idx * k_tea_block_size,tail_len);
      memset((void *)((int)&tail_word0 + tail_len),0,k_tea_block_size - tail_len);
      tea_encrypt_block(&fb_word0,ctx);
      tea_cfb_xor_block(&tail_word0,in + block_idx * k_tea_block_size,&fb_word0);
      ct_word0 = CONCAT31(CONCAT21(CONCAT11((char)tail_word0,tail_word0._2_1_),tail_word0._1_1_),
                          tail_word0._0_1_);
      ct_word1 = CONCAT31(CONCAT21(CONCAT11((char)tail_word1,tail_word1._2_1_),tail_word1._1_1_),
                          tail_word1._0_1_);
      memcpy(out + block_idx * k_tea_block_size,&ct_word0,tail_len);
    }
  }
  return;
}


