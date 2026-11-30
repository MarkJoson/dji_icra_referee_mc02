extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00441954 event_unsubscribe */

#define k_event_err_not_found 0xfffffffd /* -3: no subscriber node for event */
#define k_event_err_not_subscribed 0xfffffffc /* -4: subscription entry not found */

undefined4 event_unsubscribe(int subscriber,int event_id)

{
  int found_node;
  int_u *p_entry;
  undefined4 rc;
  int_u *p_link;
  int next_entry;
  pthread_mutex_t *p_mutex;
  
  /* Drop the user entry from its own context list, then from the matching subscriber node list. */
  found_node = event_find(event_id);
  if (found_node == 0) {
    rc = k_event_err_not_found;
  }
  else {
    p_link = (int_u *)(subscriber + 0xc);
    while (p_entry = (int_u *)*p_link, p_entry != (int_u *)0x0) {
      if (p_entry[1] == event_id) {
        if (*(int_u *)(subscriber + 8) == 1) {
          heap_free(p_entry[2]);
        }
        next_entry = *(int_u *)*p_link;
        if (!rm_quiet) dbgv("sub_unf",(unsigned)p_entry);
        heap_free(p_entry);
        *p_link = next_entry;
        break;
      }
      p_link = p_entry;
    }
    p_mutex = *(pthread_mutex_t **)(found_node + 0x24);
    pthread_mutex_lock(p_mutex);
    p_link = (int_u *)(found_node + 0x18);
    while (p_entry = (int_u *)*p_link, p_entry != (int_u *)0x0) {
      if (p_entry[1] == subscriber) {
        next_entry = *p_entry;
        if (!rm_quiet) dbgv("sub_unf",(unsigned)p_entry);
        heap_free(p_entry);
        *p_link = next_entry;
        *(int_u *)(found_node + 0x14) = *(int_u *)(found_node + 0x14) + -1;
        rc = 0;
        goto LAB_00441a4c;
      }
      p_link = p_entry;
    }
    rc = k_event_err_not_subscribed;
LAB_00441a4c:
    pthread_mutex_unlock(p_mutex);
  }
  return rc;
}


