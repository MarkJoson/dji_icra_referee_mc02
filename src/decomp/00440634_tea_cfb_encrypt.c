/* 00440634 tea_cfb_encrypt */

#define k_tea_key_size 0x10 /* TEA key length in bytes */
#define k_tea_block_size 8 /* TEA CFB block length in bytes */

void tea_cfb_encrypt(int ctx,undefined1 *out,int in,uint len)

{
  undefined1 *p_out;
  uint tail_len;
  uint block_idx;
  void *p_tail_src;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define out_byte0 (*( undefined1 * )( __frame + 0 ))
#define out_byte1 (*( undefined1 * )( __frame + 1 ))
#define out_byte2 (*( undefined1 * )( __frame + 2 ))
#define out_byte3 (*( undefined1 * )( __frame + 3 ))
#define out_byte4 (*( undefined1 * )( __frame + 4 ))
#define out_byte5 (*( undefined1 * )( __frame + 5 ))
#define out_byte6 (*( undefined1 * )( __frame + 6 ))
#define out_byte7 (*( undefined1 * )( __frame + 7 ))
#define ks_word0 (*( undefined4 * )( __frame + 8 ))
#define ks_word1 (*( undefined4 * )( __frame + 12 ))
#define in_word0 (*( undefined4 * )( __frame + 16 ))
#define in_word1 (*( undefined4 * )( __frame + 20 ))

  in_word0 = 0;
  in_word1 = 0;
  /* Full 8-byte CFB blocks first; trailing partial block goes through a zero-padded buffer. */
  ks_word0 = 0;
  ks_word1 = 0;
  if (len != 0) {
    tail_len = len & 7;
    memcpy(&ks_word0,(void *)(ctx + k_tea_key_size),k_tea_block_size);
    p_out = out;
    for (block_idx = 0; block_idx != len >> 3; block_idx = block_idx + 1) {
      tea_encrypt_block(&ks_word0,ctx);
      tea_cfb_xor_block(&ks_word0,in + block_idx * k_tea_block_size,&ks_word0);
      *p_out = (undefined1)ks_word0;
      p_out[1] = ks_word0._2_1_;
      p_out[2] = ks_word0._1_1_;
      p_out[3] = ks_word0._0_1_;
      p_out[4] = (undefined1)ks_word1;
      p_out[5] = ks_word1._2_1_;
      p_out[6] = ks_word1._1_1_;
      p_out[7] = ks_word1._0_1_;
      p_out = p_out + k_tea_block_size;
    }
    if (tail_len != 0) {
      p_tail_src = (void *)(in + block_idx * k_tea_block_size);
      memcpy(&in_word0,p_tail_src,tail_len);
      memset((void *)((int)&in_word0 + tail_len),0,k_tea_block_size - tail_len);
      tea_encrypt_block(&ks_word0,ctx);
      tea_cfb_xor_block(&in_word0,p_tail_src,&ks_word0);
      out_byte0 = (undefined1)in_word0;
      out_byte1 = in_word0._2_1_;
      out_byte2 = in_word0._1_1_;
      out_byte3 = in_word0._0_1_;
      out_byte4 = (undefined1)in_word1;
      out_byte5 = in_word1._2_1_;
      out_byte6 = in_word1._1_1_;
      out_byte7 = in_word1._0_1_;
      memcpy(out + block_idx * k_tea_block_size,&out_byte0,tail_len);
    }
  }
  return;
}


