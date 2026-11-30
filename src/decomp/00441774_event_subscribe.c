extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00441774 event_subscribe */

/* Event subscriber context offsets (shared with event_msg_process/event_unsubscribe). */
#define k_subscriber_mode_off 0x8 /* delivery mode word */
#define k_subscriber_list_off 0xc /* subscription entry list head */
/* Event node layout offsets (shared with event_create/event_publish/event_unsubscribe). */
#define k_event_node_pool_want_off 0xc /* target pool block count */
#define k_event_node_pool_have_off 0x10 /* currently pooled block count */
#define k_event_node_sub_cnt_off 0x14 /* registered subscriber count */
#define k_event_node_sublist_off 0x18 /* subscriber link list head */
#define k_event_node_mutex_off 0x24 /* embedded pthread mutex pointer */
#define k_event_sub_link_size 8 /* event-node subscriber link bytes */
#define k_event_sub_entry_size 0xc /* subscriber-side subscription entry bytes */
#define k_event_msg_hdr_size 0x14 /* per-delivery message header bytes */
#define k_event_mode_queued 0 /* mode 0: pooled packets, drained by event_msg_process */
#define k_event_mode_direct 1 /* mode 1: preallocated per-subscription message buffer */
#define k_event_err_nomem 0xffffffff /* -1: allocation failure */

undefined4
event_subscribe(int subscriber,undefined4 event_id,int msg_size,int pool_blocks,undefined4 callback)

{

  undefined4 *p_sub_link; /* event-node link holding the subscriber pointer (was puVar1) */
  undefined4 *p_sub_entry; /* subscriber-side subscription entry (was puVar2) */
  int p_msg_buf; /* direct-mode message buffer (was iVar3) */
  pthread_mutex_t *p_mutex; /* event-node mutex (was __mutex) */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define event_node (*( int (*)[2] )( __frame + 0 )) /* event node handle slot (was local_28) */
  event_node[0] = event_find(event_id);
  if ((event_node[0] != 0) || (event_create(event_node,event_id,msg_size), event_node[0] != 0)) {
    if (event_node[0] == 0) {
      return 0;
    }
    p_mutex = *(pthread_mutex_t **)(event_node[0] + k_event_node_mutex_off);
    p_sub_link = (undefined4 *)heap_malloc(k_event_sub_link_size);
    if (p_sub_link != (undefined4 *)0x0) {
      *p_sub_link = 0;
      p_sub_link[1] = subscriber;
      p_sub_entry = (undefined4 *)heap_malloc(k_event_sub_entry_size);
      { unsigned rv, rra; __asm__ volatile("move %0,$2":"=r"(rv)); __asm__ volatile("move %0,$31":"=r"(rra));
        if (!rm_quiet) dbgv("p2_v0",rv); if (!rm_quiet) dbgv("p2_ra",rra); }
      if (p_sub_entry != (undefined4 *)0x0) {
        *p_sub_entry = 0;
        p_sub_entry[1] = event_id;
        { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv));
          if ((unsigned)(uintptr_t)p_sub_entry - spv < 0x300u) {
            if (!rm_quiet) dbgv("p2_stack",(unsigned)(uintptr_t)p_sub_entry); if (!rm_quiet) dbgv("p2_sp",spv);
            if (!rm_quiet) dbgv("p2_slot",(unsigned)(uintptr_t)&p_sub_entry); if (!rm_quiet) dbgv("p2_s8",(unsigned)({unsigned x; __asm__ volatile("move %0,$30":"=r"(x)); x;})); if (!rm_quiet) dbgv("p2_id",(unsigned)event_id);
          } }
        if (*(int_u *)(subscriber + k_subscriber_mode_off) == k_event_mode_queued) {
          p_sub_entry[2] = callback;
          *p_sub_entry = *(undefined4 *)(subscriber + k_subscriber_list_off);
          *(undefined4 **)(subscriber + k_subscriber_list_off) = p_sub_entry;
          pthread_mutex_lock(p_mutex);
          if (pool_blocks != 0) {
            *(int_u *)(event_node[0] + k_event_node_pool_want_off) = *(int_u *)(event_node[0] + k_event_node_pool_want_off) + pool_blocks;
          }
          *p_sub_link = *(undefined4 *)(event_node[0] + k_event_node_sublist_off);
          *(undefined4 **)(event_node[0] + k_event_node_sublist_off) = p_sub_link;
          *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) = *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) + 1;
          pthread_mutex_unlock(p_mutex);
          { unsigned s8v; unsigned long rv2; __asm__ volatile("move %0,$30":"=r"(s8v)); rv2=*(volatile unsigned long *)(s8v+604); if (!rm_quiet) dbgv("ret_chk",(unsigned)rv2); }
          return 0;
        }
        if (*(int_u *)(subscriber + k_subscriber_mode_off) == k_event_mode_direct) {
          p_msg_buf = heap_malloc(msg_size + k_event_msg_hdr_size);
          p_sub_entry[2] = p_msg_buf;
          if (p_msg_buf == 0) {
            return k_event_err_nomem;
          }
          *p_sub_entry = *(undefined4 *)(subscriber + k_subscriber_list_off);
          *(undefined4 **)(subscriber + k_subscriber_list_off) = p_sub_entry;
          pthread_mutex_lock(p_mutex);
          *p_sub_link = *(undefined4 *)(event_node[0] + k_event_node_sublist_off);
          *(undefined4 **)(event_node[0] + k_event_node_sublist_off) = p_sub_link;
          *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) = *(int_u *)(event_node[0] + k_event_node_sub_cnt_off) + 1;
          *(int_u *)(event_node[0] + k_event_node_pool_have_off) = *(int_u *)(event_node[0] + k_event_node_pool_have_off) + 1;
          *(int_u *)(event_node[0] + k_event_node_pool_want_off) = *(int_u *)(event_node[0] + k_event_node_pool_want_off) + 1;
          pthread_mutex_unlock(p_mutex);
        }
        return 0;
      }
    }
  }
  { unsigned s8v; unsigned long rv2; __asm__ volatile("move %0,$30":"=r"(s8v)); rv2=*(volatile unsigned long *)(s8v+604); if (!rm_quiet) dbgv("ret_chk",(unsigned)rv2); }
  return k_event_err_nomem;
}


