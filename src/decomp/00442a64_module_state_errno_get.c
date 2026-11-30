/* 00442a64 module_state_errno_get */

#define k_mse_code_mask 0xff /* errno code is a single byte */

undefined1 module_state_errno_get(uint errno_code)

{
  return (&g_module_state_errno_code_tab)[errno_code & k_mse_code_mask];
}


