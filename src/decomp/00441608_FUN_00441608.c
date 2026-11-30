extern void dbgv(const char*,unsigned);
/* 00441608 FUN_00441608 */

#define k_event_err_null_out 0xfffffffe /* -2: null output pointer */
#define k_event_err_nomem 0xffffffff /* -1: allocation failure */
#define k_event_node_size 0x28 /* subscriber node bytes */
#define k_event_mutex_size 0x18 /* embedded mutex allocation bytes */
#define k_event_pool_align_add 0x17U /* pool size rounding addend */
#define k_event_pool_align_mask 0xfffffffc /* 4-byte pool alignment mask */

undefined4 event_create(int_u *out_node,undefined4 event_id,int msg_size) __asm__("FUN_00441608");
undefined4 event_create(int_u *out_node,undefined4 event_id,int msg_size)

{

  int found_node;
  undefined4 *p_sub;
  pthread_mutex_t *p_mutex;
  undefined4 rc;
  
  if (out_node == (int_u *)0x0) {
    return k_event_err_null_out;
  }
  /* Create a subscriber node for event_id unless one already exists; pool size is rounded up to 4 bytes. */
  pthread_mutex_lock((pthread_mutex_t *)&g_event_subscriber_mutex);
  found_node = event_find(event_id);
  if (found_node == 0) {
    p_sub = (undefined4 *)heap_malloc(k_event_node_size);
    if (p_sub != (undefined4 *)0x0) {
      p_mutex = (pthread_mutex_t *)heap_malloc(k_event_mutex_size);
      p_sub[9] = &p_mutex->__data;
      if (p_mutex != (pthread_mutex_t *)0x0) {
        pthread_mutex_init(p_mutex,(pthread_mutexattr_t *)0x0);
        MemPoolInit(p_sub + 7,0,0,msg_size + k_event_pool_align_add & k_event_pool_align_mask);
        p_sub[1] = event_id;
        p_sub[3] = 0;
        p_sub[4] = 0;
        p_sub[2] = msg_size;
        p_sub[6] = 0;
        *p_sub = p_event_subscriber_list;
        p_event_subscriber_list = p_sub;
        *out_node = (int)p_sub;
        goto LAB_004416e4;
      }
      heap_free(p_sub);
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_event_subscriber_mutex);
    rc = k_event_err_nomem;
  }
  else {
    *out_node = found_node;
LAB_004416e4:
    pthread_mutex_unlock((pthread_mutex_t *)&g_event_subscriber_mutex);
    rc = 0;
  }
  return rc;
}


