/* 00442bb8 module_state_errno_fault_get */

#define k_mse_fault_state_size 0x10 /* fault counter + hi/lo masks */

void module_state_errno_fault_get(void *out_state)

{
  /* Copy the fault counter and both mask words to out_state. */
  memcpy(out_state,&module_state_errno_fault,k_mse_fault_state_size);
  return;
}


