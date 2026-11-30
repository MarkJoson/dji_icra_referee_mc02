/* 004429fc module_state_errno_get_str */

#define k_mse_code_mask 0xff /* errno code is a single byte */
#define k_mse_entry_stride 0x41 /* code byte + 64-byte name per entry */

undefined * module_state_errno_get_str(uint errno_code)

{
  /* Lazily load the errno table; return the 65-byte name record for a code. */
  if (g_module_state_errno_loaded == -1) {
    module_state_errno_init();
    return (undefined *)0x0;
  }
  return &g_module_state_errno_str_tab + (errno_code & k_mse_code_mask) * k_mse_entry_stride;
}


