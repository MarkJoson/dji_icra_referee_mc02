/* Cluster: crypto_algo
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0043a1e0_FUN_0043a1e0 BYTES=3603 SHA256=74c565a252ae773bf84ab028a45e1902252df89571e1ac44c35dabc23d02772f ===== */
/* 0043a1e0 sw_sha256_transform (was FUN_0043a1e0) */
/* Renamed: param_1 -> state, param_2 -> data, param_3 -> block_count, puVar1 -> p_w, puVar2 -> p_w_next, puVar3 -> p_sched, iVar4 -> word_off, puVar5 -> p_in ... */
void sw_sha256_transform(int state,int data,int block_count) __asm__("FUN_0043a1e0");
void sw_sha256_transform(int state,int data,int block_count)

{
  undefined1 *p_w;
  undefined1 *p_w_next;
  uint *p_sched;
  int word_off;
  undefined1 *p_in;
  uint b_prev;
  undefined4 *state_out;
  undefined1 *p_data;
  uint f_prev;
  int round_val;
  uint c_cur;
  int_u *state_word_out;
  uint g_cur;
  int block_idx;
  unsigned char __pad16[16]; unsigned char __frame[300];
#define block_words (*( undefined4 * )( __frame + 0 )) /* was local_140 */
#define w_schedule (*( uint (*)[15] )( __frame + 4 )) /* was local_13c */
#define work_vars (*( uint (*)[9] )( __frame + 256 )) /* was local_40 */

  undefined1 block_end [129];
  uint sched_end [15];

  p_data = (undefined1 *)(data + 3);
  for (block_idx = 0; block_idx != block_count; block_idx = block_idx + 1) {
    p_w = (undefined1 *)((int)&block_words + 3);
    p_in = p_data;
    do {
      p_w_next = p_w + 4;
      *p_w = *p_in;
      p_w[-1] = p_in[-1];
      p_w[-2] = p_in[-2];
      p_w[-3] = p_in[-3];
      p_w = p_w_next;
      p_in = p_in + 4;
    } while (p_w_next != block_end);
    p_sched = w_schedule;
    do {
      f_prev = *p_sched;
      b_prev = p_sched[0xd];
      p_sched[0xf] = p_sched[8] + p_sched[-1] +
                    ((f_prev >> 0x12 | f_prev << 0xe) ^ (f_prev >> 7 | f_prev << 0x19) ^ f_prev >> 3) +
                    ((b_prev >> 0x13 | b_prev << 0xd) ^ (b_prev >> 0x11 | b_prev << 0xf) ^ b_prev >> 10);
      p_sched = p_sched + 1;
    } while (p_sched != sched_end);
    word_off = 0;
    do {
      state_out = (undefined4 *)((int)work_vars + word_off);
      round_val = state + word_off;
      word_off = word_off + 4;
      *state_out = *(undefined4 *)(round_val + 0x88);
    } while (word_off != 0x20);
    word_off = 0;
    b_prev = work_vars[1];
    f_prev = work_vars[5];
    while( true ) {
      g_cur = work_vars[6];
      c_cur = work_vars[2];
      work_vars[1] = work_vars[0];
      work_vars[5] = work_vars[4];
      round_val = *(int_u *)((int)w_schedule + word_off + -4) + *(int_u *)((int)&k_sha256_round_constants + word_off) +
               ((work_vars[5] >> 0xb | work_vars[5] << 0x15) ^
                (work_vars[5] >> 6 | work_vars[5] << 0x1a) ^ (work_vars[5] >> 0x19 | work_vars[5] << 7))
               + (~work_vars[5] & g_cur ^ f_prev & work_vars[5]) + work_vars[7];
      work_vars[4] = work_vars[3] + round_val;
      word_off = word_off + 4;
      work_vars[0] = ((c_cur ^ b_prev) & work_vars[1] ^ c_cur & b_prev) +
                    ((work_vars[1] >> 0xd | work_vars[1] << 0x13) ^
                     (work_vars[1] >> 2 | work_vars[1] << 0x1e) ^
                    (work_vars[1] >> 0x16 | work_vars[1] << 10)) + round_val;
      if (word_off == 0x100) break;
      work_vars[2] = b_prev;
      b_prev = work_vars[1];
      work_vars[6] = f_prev;
      f_prev = work_vars[5];
      work_vars[3] = c_cur;
      work_vars[7] = g_cur;
    }
    work_vars[2] = b_prev;
    work_vars[6] = f_prev;
    work_vars[7] = g_cur;
    work_vars[3] = c_cur;
    word_off = 0;
    do {
      round_val = state + word_off;
      state_word_out = (int_u *)((int)work_vars + word_off);
      word_off = word_off + 4;
      *(int_u *)(round_val + 0x88) = *(int_u *)(round_val + 0x88) + *state_word_out;
    } while (word_off != 0x20);
    p_data = p_data + 0x40;
  }
  return;
}



/* ===== UNIT END 0043a1e0_FUN_0043a1e0 ===== */
/* ===== UNIT BEGIN 0043a464_sw_sha256_init BYTES=811 SHA256=cf3894eeb7ecd88f6b2a1fb5a2250e313d5ffd592444c8f844f37afcbc5d8057 ===== */
/* 0043a464 sw_sha256_init */
/* Renamed: param_1 -> ctx */
#define k_sha256_iv_0 0x6a09e667
#define k_sha256_iv_1 0xbb67ae85
#define k_sha256_iv_2 0x3c6ef372
#define k_sha256_iv_3 0xa54ff53a
#define k_sha256_iv_4 0x510e527f
#define k_sha256_iv_5 0x9b05688c
#define k_sha256_iv_6 0x1f83d9ab
#define k_sha256_iv_7 0x5be0cd19

void sw_sha256_init(void *ctx)

{
  memset(ctx,0,0xa8);
  *(undefined4 *)((int)ctx + 0x88) = k_sha256_iv_0;
  *(undefined4 *)((int)ctx + 0x8c) = k_sha256_iv_1;
  *(undefined4 *)((int)ctx + 0x90) = k_sha256_iv_2;
  *(undefined4 *)((int)ctx + 0x94) = k_sha256_iv_3;
  *(undefined4 *)((int)ctx + 0x98) = k_sha256_iv_4;
  *(undefined4 *)((int)ctx + 0x9c) = k_sha256_iv_5;
  *(undefined4 *)((int)ctx + 0xa0) = k_sha256_iv_6;
  *(undefined4 *)((int)ctx + 0xa4) = k_sha256_iv_7;
  return;
}



/* ===== UNIT END 0043a464_sw_sha256_init ===== */
/* ===== UNIT BEGIN 0043a4f0_sw_sha256_update BYTES=834 SHA256=14e026a6e1c88be9b63ca4197bf6cd66dc15275a5858f0c860b3d628ba22a9c2 ===== */
/* 0043a4f0 sw_sha256_update */
/* Renamed: param_1 -> ctx, param_2 -> data, param_3 -> len, uVar1 -> tmp_u32, __n -> copy_len, iVar2 -> block_bytes */

void sw_sha256_update(int_u *ctx,void *data,uint len)

{
  uint tmp_u32;
  uint copy_len;
  int block_bytes;
  
  tmp_u32 = 0x40 - ctx[1];
  copy_len = len;
  if (tmp_u32 < len) {
    copy_len = tmp_u32;
  }
  memcpy((void *)((int)ctx + ctx[1] + 8),data,copy_len);
  if (len + ctx[1] < 0x40) {
    ctx[1] = len + ctx[1];
    return;
  }
  tmp_u32 = len - copy_len >> 6;
  sw_sha256_transform(ctx,ctx + 2,1);
  sw_sha256_transform(ctx,(int)data + copy_len,tmp_u32);
  block_bytes = (tmp_u32 + 1) * 0x40;
  tmp_u32 = len - copy_len & 0x3f;
  *ctx = *ctx + block_bytes;
  ctx[1] = tmp_u32;
  memcpy(ctx + 2,(void *)((int)data + block_bytes + -0x40 + copy_len),tmp_u32);
  return;
}



/* ===== UNIT END 0043a4f0_sw_sha256_update ===== */
/* ===== UNIT BEGIN 0043a604_sw_sha256_final BYTES=1248 SHA256=7ebb22ad64c931ba6bf297c665dacfc4ed293beb91cd70cdfd26f1c733bddd53 ===== */
/* 0043a604 sw_sha256_final */
/* Renamed: param_1 -> ctx, param_2 -> digest_out, iVar1 -> byte_idx, uVar2 -> bitlen_lo, uVar3 -> bitlen_total, uVar4 -> pad_len, iVar5 -> pos */

void sw_sha256_final(uint *ctx,int digest_out)

{
  int byte_idx;
  uint bitlen_lo;
  uint bitlen_total;
  uint pad_len;
  int pos;
  
  bitlen_lo = ctx[1];
  bitlen_total = bitlen_lo + *ctx;
  ctx[1] = bitlen_lo + 1;
  pad_len = -bitlen_lo - 9 & 0x3f;
  *ctx = bitlen_total;
  *(undefined1 *)((int)ctx + bitlen_lo + 8) = 0x80;
  memset((void *)((int)ctx + bitlen_lo + 9),0,pad_len + 4);
  pos = pad_len + ctx[1];
  *(char *)((int)ctx + pos + 0xc) = (char)((bitlen_total & 0x1fffffff) >> 0x15);
  *(char *)((int)ctx + pos + 0xd) = (char)((bitlen_total & 0x1fffffff) >> 0xd);
  *(char *)((int)ctx + pos + 0xe) = (char)((bitlen_total & 0x1fffffff) >> 5);
  ctx[1] = pos + 8U;
  *(char *)((int)ctx + pos + 0xf) = (char)bitlen_total * '\b';
  sw_sha256_transform(ctx,ctx + 2,pos + 8U >> 6);
  pos = 0;
  do {
    byte_idx = 3;
    do {
      *(char *)(digest_out + pos + byte_idx) = (char)ctx[0x22];
      byte_idx = byte_idx + -1;
      ctx[0x22] = ctx[0x22] >> 8;
    } while (byte_idx != -1);
    pos = pos + 4;
    ctx = ctx + 1;
  } while (pos != 0x20);
  return;
}



/* ===== UNIT END 0043a604_sw_sha256_final ===== */
/* ===== UNIT BEGIN 0043a708_sw_sha256 BYTES=367 SHA256=897177ea70da7ad4b34abdb3b3e1d1428be287a24496fd5fbb7513b02763279e ===== */
/* 0043a708 sw_sha256 */
/* Renamed: param_1 -> data, param_2 -> datalen, param_3 -> digest_out, auStack_b8 -> sha256_ctx */

void sw_sha256(undefined4 data,undefined4 datalen,undefined4 digest_out)

{
  undefined1 sha256_ctx [168];
  
  sw_sha256_init(sha256_ctx);
  sw_sha256_update(sha256_ctx,data,datalen);
  sw_sha256_final(sha256_ctx,digest_out);
  return;
}



/* ===== UNIT END 0043a708_sw_sha256 ===== */
/* ===== UNIT BEGIN 0043a7ac_verify_crc8 BYTES=397 SHA256=73cf34f9a3a904685bd332fd37665f89bc272460420681ff21a2f4331698f238 ===== */
/* 0043a7ac verify_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc, bVar2 -> ok */
#define k_crc8_init 0x77

bool verify_crc8(int data,uint len)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc8(data,len - 1,k_crc8_init);
      ok = *(byte *)(data + (len - 1)) == crc;
    }
  }
  return ok;
}



/* ===== UNIT END 0043a7ac_verify_crc8 ===== */
/* ===== UNIT BEGIN 0043a810_append_crc8 BYTES=317 SHA256=99d7ea4888a54348218ee42272946875a28a33f47d29ce0fcf014f10040f7cd2 ===== */
/* 0043a810 append_crc8 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc */
#define k_crc8_init 0x77

void append_crc8(int data,uint len)

{
  undefined1 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc8(data,len - 1,k_crc8_init);
    *(undefined1 *)(data + (len - 1)) = crc;
  }
  return;
}



/* ===== UNIT END 0043a810_append_crc8 ===== */
/* ===== UNIT BEGIN 0043a8ac_verify_crc16 BYTES=516 SHA256=6436ddcad0e5d0facbeffc51c62e9fb9557e306de9d81c7f728e0dc98f6d04f9 ===== */
/* 0043a8ac verify_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc, bVar2 -> ok */
#define k_crc16_init 0x1862

bool verify_crc16(int data,uint len)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc16(data,len - 2,k_crc16_init);
      ok = false;
      if ((crc & 0xff) == (uint)*(byte *)(data + (len - 2))) {
        ok = (crc >> 8 & 0xffff) == (uint)*(byte *)(data + len + -1);
      }
    }
  }
  return ok;
}



/* ===== UNIT END 0043a8ac_verify_crc16 ===== */
/* ===== UNIT BEGIN 0043a938_verify_crc16_with_crcinit BYTES=551 SHA256=7a1f9d0f67b18ecd159b250bc12b95fa48ac21a55f457210521610431eda7e8c ===== */
/* 0043a938 verify_crc16_with_crcinit */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, uVar1 -> crc, bVar2 -> ok */

bool verify_crc16_with_crcinit(int data,uint len,undefined2 crc_init)

{
  uint crc;
  bool ok;
  
  if (data == 0) {
    ok = false;
  }
  else {
    ok = false;
    if (2 < len) {
      crc = get_crc16(data,len - 2,crc_init);
      ok = false;
      if ((crc & 0xff) == (uint)*(byte *)(data + (len - 2))) {
        ok = (crc >> 8 & 0xffff) == (uint)*(byte *)(data + len + -1);
      }
    }
  }
  return ok;
}



/* ===== UNIT END 0043a938_verify_crc16_with_crcinit ===== */
/* ===== UNIT BEGIN 0043a9c4_append_crc16 BYTES=383 SHA256=d1967a536092e01dfef107d271766ad218282975397e88962e41c7e54a75d1c1 ===== */
/* 0043a9c4 append_crc16 */
/* Renamed: param_1 -> data, param_2 -> len, uVar1 -> crc */
#define k_crc16_init 0x1862

void append_crc16(int data,uint len)

{
  undefined2 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc16(data,len - 2,k_crc16_init);
    *(char *)(data + (len - 2)) = (char)crc;
    *(char *)(data + len + -1) = (char)((ushort)crc >> 8);
  }
  return;
}



/* ===== UNIT END 0043a9c4_append_crc16 ===== */
/* ===== UNIT BEGIN 0043aa28_append_crc16_with_crcinit BYTES=418 SHA256=8d147a0f7f3484df620559468db2d9c0479f34ea83dfe21c2e98400e8f1a0ff8 ===== */
/* 0043aa28 append_crc16_with_crcinit */
/* Renamed: param_1 -> data, param_2 -> len, param_3 -> crc_init, uVar1 -> crc */

void append_crc16_with_crcinit(int data,uint len,undefined2 crc_init)

{
  undefined2 crc;
  
  if ((data != 0) && (2 < len)) {
    crc = get_crc16(data,len - 2,crc_init);
    *(char *)(data + (len - 2)) = (char)crc;
    *(char *)(data + len + -1) = (char)((ushort)crc >> 8);
  }
  return;
}



/* ===== UNIT END 0043aa28_append_crc16_with_crcinit ===== */
/* ===== UNIT BEGIN 00440480_FUN_00440480 BYTES=722 SHA256=00e4c7b3168115fd91c966e139e3fa22ec64cc226e79fb84458d893ee1696b50 ===== */
/* 00440480 tea_encrypt_block (was FUN_00440480) */

#define k_tea_delta (-0x61c88647) /* TEA round delta (0x9e3779b9 as int) */
#define k_tea_final_sum (-0x1c886470) /* 16 * delta: loop stop value */
void tea_encrypt_block(uint *block,int_u *key) __asm__("FUN_00440480");
void tea_encrypt_block(uint *block,int_u *key)

{
  uint v1;
  uint v0;
  int sum;
  
  v0 = *block;
  v1 = block[1];
  /* TEA 16-cycle encrypt: v0/v1 are the two 32-bit block words. */
  sum = 0;
  do {
    sum = sum + k_tea_delta;
    v0 = v0 + (v1 * 0x10 + *key ^ (v1 >> 5) + key[1] ^ v1 + sum);
    v1 = v1 + (v0 * 0x10 + key[2] ^ (v0 >> 5) + key[3] ^ v0 + sum);
  } while (sum != k_tea_final_sum);
  *block = v0;
  block[1] = v1;
  return;
}



/* ===== UNIT END 00440480_FUN_00440480 ===== */
/* ===== UNIT BEGIN 00440500_FUN_00440500 BYTES=646 SHA256=9a0006fb55884bdd69173a43d3fd0dd1306b8708fa736a743ee6ced37fec614b ===== */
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



/* ===== UNIT END 00440500_FUN_00440500 ===== */
/* ===== UNIT BEGIN 0044057c_tea_init_ctx_iv BYTES=1400 SHA256=0bb984311bd9caa1294f755697ad02bcd27de64b1acf571a78bae071018fedd1 ===== */
/* 0044057c tea_init_ctx_iv */

#define k_tea_key_size 0x10 /* TEA key length in bytes */
#define k_tea_iv_size 8 /* TEA CFB IV length in bytes */

void tea_init_ctx_iv(void *ctx,int key,int iv)

{
  undefined1 *p_key_prev;
  undefined1 *p_key_dst;
  undefined1 *p_key_dst_next;
  void *p_ctx;
  undefined1 *p_iv_dst;
  undefined1 *p_iv_src;
  undefined1 *p_key_src;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define iv_store (*( undefined1 (*)[16] )( __frame + 0 ))
#define key_store (*( undefined1 (*)[16] )( __frame + 16 ))

  /* Reverse key and IV bytes into host-endian storage at ctx[0..0x10) / ctx[0x10..0x18). */
  p_key_src = (undefined1 *)(key + 3);
  p_key_dst = key_store;
  p_iv_dst = iv_store;
  p_iv_src = (undefined1 *)(iv + 3);
  do {
    p_key_dst_next = p_key_dst + 4;
    *p_key_dst = *p_key_src;
    p_key_dst[1] = p_key_src[-1];
    p_key_dst[2] = p_key_src[-2];
    p_key_prev = p_key_src + -3;
    p_key_src = p_key_src + 4;
    p_key_dst[3] = *p_key_prev;
    *p_iv_dst = *p_iv_src;
    p_iv_dst[1] = p_iv_src[-1];
    p_iv_dst[2] = p_iv_src[-2];
    p_iv_dst[3] = p_iv_src[-3];
    p_key_dst = p_key_dst_next;
    p_iv_dst = p_iv_dst + 4;
    p_iv_src = p_iv_src + 4;
  } while (p_key_dst_next != key_store + k_tea_key_size);
  p_ctx = memcpy(ctx,key_store,k_tea_key_size);
  memcpy((void *)((int)p_ctx + k_tea_key_size),iv_store,k_tea_iv_size);
  return;
}



/* ===== UNIT END 0044057c_tea_init_ctx_iv ===== */
/* ===== UNIT BEGIN 00440634_tea_cfb_encrypt BYTES=2483 SHA256=49dc2e6e0c68547bf49a66d944927aedca4dfae9e61ff2d0911eeae847e8d2c6 ===== */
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



/* ===== UNIT END 00440634_tea_cfb_encrypt ===== */
/* ===== UNIT BEGIN 004407f4_tea_cfb_decrypt BYTES=2359 SHA256=a3aa097da691ee6c9c7fbce114a89760551d1acc92ab7252c2a0f3ccb8e1614e ===== */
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



/* ===== UNIT END 004407f4_tea_cfb_decrypt ===== */
/* ===== UNIT BEGIN 00440b8c_AES_init_ctx_iv BYTES=346 SHA256=72510b913b05728dc9439edcf1cd796beeaa10dee8846ed889a2cc6be6b98e32 ===== */
/* 00440b8c AES_init_ctx_iv */

#define k_aes_ctx_iv_off 0xb0 /* AES context IV offset in bytes */
#define k_aes_iv_size 0x10 /* AES IV length in bytes */

void AES_init_ctx_iv(int ctx,undefined4 key,void *iv)

{
  aes_key_expansion((undefined1 *)ctx,(undefined1 *)key);
  memcpy((void *)(ctx + k_aes_ctx_iv_off),iv,k_aes_iv_size);
  return;
}



/* ===== UNIT END 00440b8c_AES_init_ctx_iv ===== */
/* ===== UNIT BEGIN 00440bc8_AES_ctx_set_iv BYTES=271 SHA256=814d644a43db7d7101b239a1e20b9f184a3b0995767e16e2a7e3b5348d5b23d9 ===== */
/* 00440bc8 AES_ctx_set_iv */

#define k_aes_ctx_iv_off 0xb0 /* AES context IV offset in bytes */
#define k_aes_iv_size 0x10 /* AES IV length in bytes */

void AES_ctx_set_iv(int ctx,void *iv)

{
  memcpy((void *)(ctx + k_aes_ctx_iv_off),iv,k_aes_iv_size);
  return;
}



/* ===== UNIT END 00440bc8_AES_ctx_set_iv ===== */
/* ===== UNIT BEGIN 00440bd4_AES_CTR_xcrypt_buffer BYTES=4712 SHA256=9699b408d8e8b0d4e59f1efe69bee4f2da6b62904858ab31fdab6f470a2999d8 ===== */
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



/* ===== UNIT END 00440bd4_AES_CTR_xcrypt_buffer ===== */
