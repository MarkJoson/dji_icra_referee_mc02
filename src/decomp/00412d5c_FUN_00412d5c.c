/* 00412d5c lurk_state_set_handle (was FUN_00412d5c) */
/* event_id: unused; payload: lurk-state event data */

void lurk_state_set_handle(undefined4 event_id,int payload) __asm__("FUN_00412d5c");
void lurk_state_set_handle(undefined4 event_id,int payload)

{
  lurk_state = *(undefined1 *)(payload + 0xf);
  return;
}


