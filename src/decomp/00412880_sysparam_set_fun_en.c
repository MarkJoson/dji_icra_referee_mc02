/* 00412880 sysparam_set_fun_en */

/* file-local function-mask constant */
#define k_func_index_mask 0x1f /* shift amount mask for 32 function bits */

void sysparam_set_fun_en(uint func_id,char enabled)

{
  uint func_bit;
  
  pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
  func_bit = 1 << (func_id & k_func_index_mask);
  if (enabled == '\0') {
    g_sysparam_fun_mask = ~func_bit & g_sysparam_fun_mask;
  }
  else {
    g_sysparam_fun_mask = func_bit | g_sysparam_fun_mask;
  }
  g_sysparam_dirty = 1;
  pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  return;
}


