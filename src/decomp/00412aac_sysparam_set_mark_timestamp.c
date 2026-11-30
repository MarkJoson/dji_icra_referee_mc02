/* 00412aac sysparam_set_mark_timestamp */

/* file-local mark-timestamp constants */
#define k_mark_timestamp_magic (-0x1bf600a3) /* first word validating a mark-timestamp block */
#define k_mark_timestamp_size 0x15 /* mark-timestamp block bytes */
#define k_mark_ts_result_error 0xffffffff /* invalid-input result */

undefined4 sysparam_set_mark_timestamp(int_u *mark_ts)

{
  int compare_result;
  undefined4 result;
  
  if ((mark_ts == (int_u *)0x0) || (*mark_ts != k_mark_timestamp_magic)) {
    result = k_mark_ts_result_error;
  }
  else {
    compare_result = memcmp(&g_sysparam_mark_timestamp,mark_ts,k_mark_timestamp_size);
    result = 0;
    if (compare_result != 0) {
      pthread_mutex_lock((pthread_mutex_t *)&g_sysparam_mutex);
      memcpy(&g_sysparam_mark_timestamp,mark_ts,k_mark_timestamp_size);
      g_sysparam_dirty = 1;
      pthread_mutex_unlock((pthread_mutex_t *)&g_sysparam_mutex);
      result = 0;
    }
  }
  return result;
}


