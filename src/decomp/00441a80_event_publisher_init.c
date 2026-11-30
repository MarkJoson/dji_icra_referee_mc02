/* 00441a80 event_publisher_init */

int event_publisher_init(int_u *out_node,undefined4 event_id,undefined4 msg_size)

{
  int rc;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define found_slot (*( int (*)[2] )( __frame + 0 ))
#define event_id_copy (*( undefined4 * )( __frame + 8 ))
#define msg_size_copy (*( undefined4 * )( __frame + 12 ))

  event_id_copy = event_id;
  msg_size_copy = msg_size;
  /* Reuse an existing subscriber node for event_id or create one, then return it via out_node. */
  found_slot[0] = event_find(event_id);
  if (found_slot[0] == 0) {
    rc = event_create(found_slot,event_id_copy,msg_size_copy);
    if (rc == 0) {
      *out_node = found_slot[0];
    }
  }
  else {
    *out_node = found_slot[0];
    rc = 0;
  }
  return rc;
}


