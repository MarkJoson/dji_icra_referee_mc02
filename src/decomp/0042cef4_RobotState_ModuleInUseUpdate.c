/* 0042cef4 RobotState_ModuleInUseUpdate */

void RobotState_ModuleInUseUpdate(byte *cfg_bytes)

{
  /* wave 2: The config bytes pack module counts in nibble/bit fields; counts are clamped and summed, then expanded into the 64-bit in-use mask. */
  byte cfg_byte1;
  byte cfg_byte5;
  byte cfg_byte2;
  bool loop_cond;
  byte bits6_or_idx;
  byte cnt_pair_b2;
  byte cnt_b1_nibble_min1;
  uint shift_idx;
  char cnt_sum_char;
  uint cnt_sum_or_mask_lo;
  uint mask_hi;
  uint mask_lo;
  byte cnt_b1_nibble;
  uint cnt_b2_bits6;
  char cnt_b2_bits4_min1;
  uint cnt_b2_bits4;
  char cnt_b2_bits2_min1;
  uint cnt_b2_bits2;
  char cnt_b1_bits4_min1;
  uint cnt_b1_bits4;
  uint cnt_b5_bits3;
  uint cnt_b4_bits3;
  byte has_b4_bit1;
  undefined8 shift_result;
  
  cfg_byte1 = cfg_bytes[1];
  cnt_sum_or_mask_lo = (uint)(*cfg_bytes >> 4) + (*cfg_bytes & 0xf);
  cnt_sum_char = (char)cnt_sum_or_mask_lo;
  cfg_byte5 = cfg_bytes[5];
  cnt_pair_b2 = (cfg_bytes[2] & 3) + (cfg_byte1 >> 6);
  has_b4_bit1 = cfg_bytes[4] >> 1 & 1;
  cfg_byte2 = cfg_bytes[2];
  cnt_b4_bits3 = cfg_bytes[4] >> 3 & 7;
  cnt_b1_nibble = cfg_bytes[1] & 0xf;
  cnt_b5_bits3 = cfg_bytes[5] >> 3 & 3;
  cnt_b1_bits4 = cfg_byte1 >> 4 & 3;
  cnt_b1_bits4_min1 = (char)cnt_b1_bits4;
  cnt_b2_bits2 = cfg_byte2 >> 2 & 3;
  cnt_b2_bits2_min1 = (char)cnt_b2_bits2;
  cnt_b2_bits4 = cfg_byte2 >> 4 & 3;
  cnt_b2_bits4_min1 = (char)cnt_b2_bits4;
  bits6_or_idx = cfg_byte2 >> 6;
  cnt_b2_bits6 = (uint)bits6_or_idx;
  cnt_b1_nibble_min1 = cnt_b1_nibble;
  if ((cfg_bytes[1] & 0xf) != 0) {
    cnt_b1_nibble_min1 = 1;
  }
  if ((cfg_byte1 >> 4 & 3) != 0) {
    cnt_b1_bits4_min1 = '\x01';
  }
  if ((cfg_byte2 >> 2 & 3) != 0) {
    cnt_b2_bits2_min1 = '\x01';
  }
  if ((cfg_byte2 >> 4 & 3) != 0) {
    cnt_b2_bits4_min1 = '\x01';
  }
  if (cnt_b2_bits6 != 0) {
    bits6_or_idx = 1;
  }
  if (10 < cnt_sum_or_mask_lo) {
    cnt_sum_char = '\n';
  }
  if (3 < cnt_pair_b2) {
    cnt_pair_b2 = 3;
  }
  g_robot_state_module_inuse_cnt = (char)cnt_b4_bits3 + has_b4_bit1 + (char)(cfg_byte5 & 3) + (char)cnt_b5_bits3 + cnt_b1_nibble_min1 + cnt_b1_bits4_min1 + cnt_b2_bits2_min1
                 + cnt_b2_bits4_min1 + bits6_or_idx + cnt_sum_char + cnt_pair_b2;
  if (g_robot_state_work_mode == '\x02') {
    g_robot_state_module_inuse_cnt = g_robot_state_module_inuse_cnt + '\x01';
  }
  mask_hi = 0;
  mask_lo = 0;
  for (shift_idx = 0; shift_idx < cnt_sum_or_mask_lo; shift_idx = shift_idx + 1 & 0xff) {
    shift_result = __ashldi3(0,1,shift_idx + 1);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (bits6_or_idx = 0; bits6_or_idx < cnt_b1_nibble; bits6_or_idx = bits6_or_idx + 1) {
    shift_result = __ashldi3(0,1,bits6_or_idx);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b1_bits4; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x11);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  bits6_or_idx = 0;
  while (loop_cond = bits6_or_idx < has_b4_bit1, bits6_or_idx = bits6_or_idx + 1, loop_cond) {
    mask_lo = mask_lo | 0x40000;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b4_bits3; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x13);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < (cfg_byte5 & 3); cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x1a);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  for (cnt_sum_or_mask_lo = 0; cnt_sum_or_mask_lo < cnt_b5_bits3; cnt_sum_or_mask_lo = cnt_sum_or_mask_lo + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_sum_or_mask_lo + 0x1d);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    mask_lo = (uint)shift_result | mask_lo;
  }
  if ((cfg_byte1 & 0xc0) == 0x40) {
    cnt_sum_or_mask_lo = mask_lo | 0x800;
  }
  else {
    cnt_sum_or_mask_lo = mask_lo | 0x2800;
    g_robot_state_module_inuse_mask_lo = mask_lo;
    if ((cfg_byte1 & 0xc0) != 0x80) goto LAB_0042d25c;
  }
  g_robot_state_module_inuse_mask_lo = cnt_sum_or_mask_lo;
LAB_0042d25c:
  if ((cfg_byte2 & 3) == 1) {
    g_robot_state_module_inuse_mask_lo = g_robot_state_module_inuse_mask_lo | 0x1000;
  }
  cnt_sum_or_mask_lo = g_robot_state_module_inuse_mask_lo;
  g_robot_state_module_inuse_mask_hi = mask_hi;
  for (cnt_b1_bits4 = 0; cnt_b1_bits4 < cnt_b2_bits2; cnt_b1_bits4 = cnt_b1_bits4 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b1_bits4 + 0xf);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  for (cnt_b2_bits2 = 0; cnt_b2_bits2 < cnt_b2_bits4; cnt_b2_bits2 = cnt_b2_bits2 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b2_bits2 + 0xe);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  for (cnt_b2_bits4 = 0; cnt_b2_bits4 < cnt_b2_bits6; cnt_b2_bits4 = cnt_b2_bits4 + 1 & 0xff) {
    shift_result = __ashldi3(0,1,cnt_b2_bits4 + 0x10);
    mask_hi = (uint)((ulonglong)shift_result >> 0x20) | mask_hi;
    cnt_sum_or_mask_lo = (uint)shift_result | cnt_sum_or_mask_lo;
  }
  g_robot_state_module_inuse_mask_hi = mask_hi;
  g_robot_state_module_inuse_mask_lo = cnt_sum_or_mask_lo;
  return;
}


