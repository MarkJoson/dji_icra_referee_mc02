/* 00442a4c module_state_errno_set */

#define k_mse_code_mask 0xff /* errno code is a single byte */

void module_state_errno_set(uint errno_code,undefined1 code_value)

{
  (&g_module_state_errno_code_tab)[errno_code & k_mse_code_mask] = code_value;
  return;
}


