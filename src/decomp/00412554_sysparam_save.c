/* 00412554 sysparam_save */

/* file-local sysparam constants */
#define k_sysparam_block_size 0x54 /* persisted sysparam block bytes (param id 1) */
#define k_sysparam_save_retries '\x04' /* write/verify attempts before reporting failure */

undefined4 sysparam_save(void)

{
  undefined4 save_result;
  int compare_result;
  char retry_count;
  undefined1 param_snapshot [88]; /* persisted block read back for verify */
  
  save_result = 0;
  if (g_sysparam_dirty != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
    param_read(0,1,param_snapshot);
    compare_result = memcmp(param_snapshot,&g_sysparam_magic,k_sysparam_block_size);
    save_result = 0;
    if (compare_result != 0) {
      retry_count = k_sysparam_save_retries;
      save_result = 0;
      while (retry_count = retry_count + -1, retry_count != '\0') {
        param_write(0,1,&g_sysparam_magic,k_sysparam_block_size);
        param_read(0,1,param_snapshot);
        compare_result = memcmp(param_snapshot,&g_sysparam_magic,k_sysparam_block_size);
        if (compare_result == 0) {
          g_sysparam_dirty = '\0';
          break;
        }
        save_result = 0xffffffff;
      }
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
  }
  return save_result;
}


