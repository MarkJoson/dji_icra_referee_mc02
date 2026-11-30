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


