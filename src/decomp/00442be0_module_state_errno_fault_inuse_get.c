/* 00442be0 module_state_errno_fault_inuse_get */

#define k_mse_fault_bits 0x40 /* 64 fault bits in the mask */

char * module_state_errno_fault_inuse_get(char *out_info)

{
  uint shift_out;
  int bit_idx;
  char inuse_count;
  undefined1 module_inuse [8];
  unsigned char __pad16[16]; unsigned char __frame[32];
#define mask_hi (*( uint * )( __frame + 0 ))
#define mask_lo (*( uint * )( __frame + 4 ))

  /* Count fault bits that correspond to modules currently in use. */
  RobotState_ModuleGetInUse(module_inuse);
  mask_hi = mask_hi & g_module_state_errno_fault_mask_hi;
  mask_lo = mask_lo & g_module_state_errno_fault_mask_lo;
  bit_idx = 0;
  inuse_count = '\0';
  do {
    __lshrdi3(mask_hi,mask_lo,bit_idx);
    if ((shift_out & 1) != 0) {
      inuse_count = inuse_count + '\x01';
    }
    bit_idx = bit_idx + 1;
  } while (bit_idx != k_mse_fault_bits);
  *out_info = inuse_count;
  *(uint *)(out_info + 8) = mask_hi;
  *(uint *)(out_info + 0xc) = mask_lo;
  return out_info;
}


