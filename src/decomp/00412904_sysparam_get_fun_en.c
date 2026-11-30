/* 00412904 sysparam_get_fun_en */

/* file-local function-mask constant */
#define k_func_index_mask 0x1f /* shift amount mask for 32 function bits */

bool sysparam_get_fun_en(uint func_id)

{
  return (1 << (func_id & k_func_index_mask) & g_sysparam_fun_mask) != 0;
}


