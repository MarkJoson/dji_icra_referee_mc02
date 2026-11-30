/* 0043c07c protocol_remove_resend_node */
/* Renamed: param_1 -> route_key, param_2 -> seq, iVar1 -> prev_node, iVar2 -> node, iVar3 -> next_node, iVar5 -> list_end, uVar4 -> err, local_20 -> send_obj ... */

undefined4 protocol_remove_resend_node(undefined4 route_key,short seq)

{
  int prev_node;
  int node;
  int next_node;
  undefined4 err;
  int list_end;
  undefined1 route_info [8];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define send_obj (*( int (*)[3] )( __frame + 0 )) /* was local_20 */
  node = protocol_port_get_send_object(route_key,send_obj,route_info,1);
  prev_node = send_obj[0];
  if (node == 0) {
    pthread_mutex_lock((pthread_mutex_t *)(send_obj[0] + 0x1c));
    list_end = prev_node + 8;
    node = *(int_u *)(prev_node + 0xc);
    prev_node = *(int_u *)(node + 4);
    while (next_node = prev_node, node != list_end) {
      if (*(short_u *)(node + 0xe) == seq) {
        if (*(code **)(node + 0x28) != (code *)0x0) {
          (**(code **)(node + 0x28))(node);
        }
        *(undefined1 *)(node + 0x10) = 0xff;
        break;
      }
      prev_node = *(int_u *)(next_node + 4);
      node = next_node;
    }
    pthread_mutex_unlock((pthread_mutex_t *)(send_obj[0] + 0x1c));
    err = 0;
    if (node == list_end) {
      err = 0x10;
    }
  }
  else {
    err = 0x17;
  }
  return err;
}


