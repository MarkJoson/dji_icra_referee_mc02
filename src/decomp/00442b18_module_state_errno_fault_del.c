/* 00442b18 module_state_errno_fault_del */

void module_state_errno_fault_del(undefined1 fault_bit)

{
  uint old_mask_hi;
  uint old_mask_lo;
  uint shift_out;
  undefined8 bit_value;
  
  /* Clear the fault bit in the 64-bit mask and drop the fault counter if it was set. */
  old_mask_lo = g_module_state_errno_fault_mask_lo;
  old_mask_hi = g_module_state_errno_fault_mask_hi;
  __lshrdi3(g_module_state_errno_fault_mask_hi,g_module_state_errno_fault_mask_lo,fault_bit);
  if ((shift_out & 1) != 0) {
    module_state_errno_fault = module_state_errno_fault + -1;
  }
  bit_value = __ashldi3(0,1,fault_bit);
  g_module_state_errno_fault_mask_hi = ~(uint)((ulonglong)bit_value >> 0x20) & old_mask_hi;
  g_module_state_errno_fault_mask_lo = ~(uint)bit_value & old_mask_lo;
  return;
}


