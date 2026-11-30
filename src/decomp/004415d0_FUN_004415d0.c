/* 004415d0 event_find (was FUN_004415d0) */

#define k_heap_base 0x4a2000u /* lowest valid heap address (diagnostic range check) */
#define k_heap_end 0x18b0000u /* end of the valid heap range */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
int event_find(int event_id) __asm__("FUN_004415d0");
int event_find(int event_id)

{
  int_u *p_node;

  /* Walk the global subscriber list looking for the node whose [1] field is event_id. */
  p_node = (int_u *)p_event_subscriber_list;
  while (p_node != (int_u *)0x0) {
    int next_node;
    if ((unsigned)p_node - k_heap_base >= k_heap_end - k_heap_base) {
      if (!rm_quiet) dbgv("badnode",(unsigned)p_node);
      if (!rm_quiet) dbgv("b0",(unsigned)*p_node); if (!rm_quiet) dbgv("b1",(unsigned)p_node[1]);
    }
    if (p_node[1] == event_id) break;
    next_node = *p_node;
    p_node = (int_u *)next_node;
  }
  return (int)p_node;
}
