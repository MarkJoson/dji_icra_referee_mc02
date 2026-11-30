extern void dbgv(const char*,unsigned); extern int rm_quiet;
#include <stdlib.h>
/* 00441ae8 event_publish */

#define k_event_err_null 0xfffffffe /* -2: null handle or payload */
#define k_event_err_too_big 0xfffffffb /* -5: payload exceeds subscriber capacity */
#define k_event_err_nomem 0xffffffff /* -1: packet pool exhausted */
#define k_event_pool_align_add 0x17U /* pool size rounding addend */
#define k_heap_hi_limit 0x10000000u /* upper sanity bound for heap pointers */
#define k_heap_lo_limit 0x10000u /* lower sanity bound for heap pointers */

undefined4 event_publish(int_u *sub_handle,void *payload,size_t payload_len)

{
  undefined4 rc;
  undefined4 *p_pkt;
  int scratch;
  int_u *p_event_ref;
  int_u *p_ctx;
  int_u *p_entry;
  int grow_count;
  pthread_mutex_t *p_mutex;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define now_ts (*( timeval * )( __frame + 0 ))
  /* Publishing is disabled in this build (unconditional early return). */
  if (1) return 0;
  now_ts.tv_sec = 0;
  now_ts.tv_usec = 0;
  gettimeofday(&now_ts,(__timezone_ptr_t)0x0);
  rc = k_event_err_null;
  if (sub_handle != (int_u *)0x0) {
    if (*(int_u *)(*sub_handle + 8) < (int)payload_len) {
      rc = k_event_err_too_big;
    }
    else {
      if (payload != (void *)0x0) {
        p_entry = *(int_u **)(*sub_handle + 0x18);
        rc = 0;
        if (p_entry != (int_u *)0x0) {
          do {
            p_ctx = (int_u *)p_entry[1];
            if (p_ctx[2] == 0) {
              p_mutex = *(pthread_mutex_t **)(*sub_handle + 0x24);
              pthread_mutex_lock(p_mutex);
              p_pkt = (undefined4 *)MemGetBlk(*sub_handle + 0x1c);
              if (p_pkt == (undefined4 *)0x0) {
                scratch = *sub_handle;
                grow_count = *(int_u *)(scratch + 0xc) - *(int_u *)(scratch + 0x10);
                if (*(int_u *)(scratch + 0x10) < *(int_u *)(scratch + 0xc)) {
                  if (2 < grow_count) {
                    grow_count = 2;
                  }
                  scratch = heap_malloc((*(int_u *)(scratch + 8) + k_event_pool_align_add & 0xfffffffc) * grow_count);
                  if (scratch != 0) {
                    MemAddBlksToPool(*sub_handle + 0x1c,scratch,grow_count);
                    *(int_u *)(*sub_handle + 0x10) = *(int_u *)(*sub_handle + 0x10) + grow_count;
                    p_pkt = (undefined4 *)MemGetBlk(*sub_handle + 0x1c);
                  }
                }
              }
              pthread_mutex_unlock(p_mutex);
              if (p_pkt == (undefined4 *)0x0) {
                rc = k_event_err_nomem;
              }
              else {
                memcpy(p_pkt + 5,payload,payload_len);
                scratch = *sub_handle;
                *p_pkt = 0;
                p_pkt[1] = scratch;
                p_pkt[4] = payload_len;
                p_pkt[2] = now_ts.tv_sec;
                p_pkt[3] = now_ts.tv_usec;
                p_mutex = (pthread_mutex_t *)p_ctx[4];
                pthread_mutex_lock(p_mutex);
                if ((uint)*p_ctx >= k_heap_hi_limit || ((uint)*p_ctx < k_heap_lo_limit)) {
                  if (!rm_quiet) dbgv("pub_badhead",(unsigned)*p_ctx); if (!rm_quiet) dbgv("pub_hsub",(unsigned)p_ctx);
                }
                if (*p_ctx == 0) {
                  *p_ctx = (int)p_pkt;
                }
                else {
                  if ((uint)p_ctx[1] >= k_heap_hi_limit || ((uint)p_ctx[1] < k_heap_lo_limit)) {
                    if (!rm_quiet) dbgv("pub_badtail",(unsigned)p_ctx[1]); if (!rm_quiet) dbgv("pub_tsub",(unsigned)p_ctx);
                  }
                  *(undefined4 **)p_ctx[1] = p_pkt;
                }
                p_ctx[1] = (int)p_pkt;
LAB_00441d44:
                pthread_mutex_unlock(p_mutex);
              }
            }
            else {
              for (p_event_ref = (int_u *)p_ctx[3]; p_event_ref != (int_u *)0x0; p_event_ref = (int_u *)*p_event_ref) {
                if (p_event_ref[1] == *(int_u *)(*sub_handle + 4)) {
                  scratch = p_event_ref[2];
                  if (scratch == 0) {
                    rc = 0xfffffffc;
                    goto LAB_00441d58;
                  }
                  p_mutex = (pthread_mutex_t *)p_ctx[4];
                  pthread_mutex_lock(p_mutex);
                  memcpy((void *)(scratch + 0x14),payload,payload_len);
                  *(int_u *)(scratch + 4) = *sub_handle;
                  *(__time_t *)(scratch + 8) = now_ts.tv_sec;
                  *(__suseconds_t *)(scratch + 0xc) = now_ts.tv_usec;
                  goto LAB_00441d44;
                }
              }
              rc = 0xfffffffc;
            }
LAB_00441d58:
            p_entry = (int_u *)*p_entry;
            if (p_entry == (int_u *)0x0) {
              return rc;
            }
          } while( true );
        }
      }
      rc = k_event_err_null;
    }
  }
  return rc;
}


