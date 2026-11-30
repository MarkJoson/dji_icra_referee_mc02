/* 00441ed4 event_msg_get_last */

#define k_event_err_null 0xfffffffe /* -2: null output buffer */
#define k_event_err_not_subscribed 0xfffffffc /* -4: subscription entry not found */
#define k_event_err_no_data 0xfffffffd /* -3: no message received yet */

undefined4 event_msg_get_last(int sub_ctx,int event_id,void *out_buf,undefined4 *out_time)

{
  int_u *p_reg;
  undefined4 rc;
  int pkt;
  pthread_mutex_t *p_mutex;
  
  /* Copy the most recent message for event_id and optionally its timestamp. */
  if (out_buf == (void *)0x0) {
    rc = k_event_err_null;
  }
  else {
    for (p_reg = *(int_u **)(sub_ctx + 0xc); p_reg != (int_u *)0x0; p_reg = (int_u *)*p_reg) {
      if (p_reg[1] == event_id) {
        pkt = p_reg[2];
        if (pkt == 0) {
          return k_event_err_not_subscribed;
        }
        if (*(int_u *)(pkt + 4) == 0) {
          return k_event_err_no_data;
        }
        p_mutex = *(pthread_mutex_t **)(sub_ctx + 0x10);
        pthread_mutex_lock(p_mutex);
        memcpy(out_buf,(void *)(pkt + 0x14),*(size_t *)(*(int_u *)(pkt + 4) + 8));
        if (out_time != (undefined4 *)0x0) {
          *out_time = *(undefined4 *)(pkt + 8);
          out_time[1] = *(undefined4 *)(pkt + 0xc);
        }
        pthread_mutex_unlock(p_mutex);
        return 0;
      }
    }
    rc = k_event_err_not_subscribed;
  }
  return rc;
}


