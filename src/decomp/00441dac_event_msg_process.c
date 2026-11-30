/* 00441dac event_msg_process */

void event_msg_process(undefined4 *sub_ctx)

{
  int_u *p_reg;
  undefined4 *p_pkt;
  pthread_mutex_t *p_mutex;
  code *callback;
  int event_id;
  undefined1 start_ts [12];
  
  /* Pop one packet, invoke the matching registered callback, then return the block to the pool. */
  do {
    p_mutex = (pthread_mutex_t *)sub_ctx[4];
    pthread_mutex_lock(p_mutex);
    p_pkt = (undefined4 *)*sub_ctx;
    if (p_pkt == (undefined4 *)0x0) {
      *sub_ctx = 0;
    }
    else {
      *sub_ctx = *p_pkt;
    }
    pthread_mutex_unlock(p_mutex);
    if (p_pkt == (undefined4 *)0x0) {
      return;
    }
    event_id = *(int_u *)(p_pkt[1] + 4);
    for (p_reg = (int_u *)sub_ctx[3]; p_reg != (int_u *)0x0; p_reg = (int_u *)*p_reg) {
      if (p_reg[1] == event_id) {
        callback = (code *)p_reg[2];
        if (callback != (code *)0x0) {
          get_systemtime(1,start_ts);
          (*callback)(event_id,p_pkt + 5,p_pkt[4],p_pkt + 2);
          get_timediff_us(1,start_ts);
        }
        break;
      }
    }
    p_mutex = *(pthread_mutex_t **)(p_pkt[1] + 0x24);
    pthread_mutex_lock(p_mutex);
    MemPutBlk(p_pkt[1] + 0x1c,p_pkt);
    pthread_mutex_unlock(p_mutex);
  } while( true );
}


