/* 0043be60 protocol_pack_forward */
/* Renamed: param_1 -> pack, param_2 -> len, param_3 -> pkt_type, sVar1 -> seq, iVar2 -> rc, iVar3 -> prev, __s -> node, local_28 -> send_obj ... */

int protocol_pack_forward(void *pack,size_t len,char pkt_type)

{
  short seq;
  int rc;
  int_u *node;
  int prev;
  undefined1 desc [6];
  unsigned char __pad16[16]; unsigned char __frame[65557];
#define robot_id (*( undefined2 * )( __frame + 0 )) /* was local_3a */
#define route_key (*( undefined4 * )( __frame + 2 )) /* was local_38 */
#define cmd_id (*( uint * )( __frame + 6 )) /* was local_34 */
#define route_info (*( char (*)[8] )( __frame + 10 )) /* was local_30 */

  int_u *send_obj [2];
  
  protocol_get_pack_desc(pack,desc);
  rc = protocol_port_get_send_object_with_callback
                    ((uint)robot_id << 0x10,route_key,cmd_id >> 8 & 0xffff,send_obj,route_info);
  if (route_info[0] != pkt_type) {
    if ((robot_id._0_1_ != -1) && (((byte)robot_id & 0x1f) != 0x1f)) {
      pkt_type = '\a';
    }
    if (rc == 0) {
      node = (int_u *)protocol_port_zalloc(len + 0x2c);
      if (node == (int_u *)0x0) {
        rc = 0xf;
      }
      else {
        memcpy(node + 0xb,pack,len);
        memset(node,0,0x2c);
        node[2] = (int)(node + 0xb);
        *(short_u *)(node + 3) = (short)len;
        *(undefined1 *)(node + 4) = 1;
        *(char *)((int)node + 0x12) = pkt_type;
        memcpy((void *)((int)node + 0x13),route_info,7);
        pthread_mutex_lock((pthread_mutex_t *)(send_obj[0] + 7));
        seq = *(short_u *)(send_obj[0] + 5);
        *(short_u *)(send_obj[0] + 5) = seq + 1;
        *(short_u *)((int)node + 0xe) = seq;
        prev = *send_obj[0];
        *(int_u **)(prev + 4) = node;
        *node = prev;
        node[1] = (int)send_obj[0];
        *send_obj[0] = (int)node;
        *(char *)((int)send_obj[0] + 0x16) = *(char *)((int)send_obj[0] + 0x16) + '\x01';
        pthread_mutex_unlock((pthread_mutex_t *)(send_obj[0] + 7));
        protocol_add_send_node_callback(send_obj[0],(uint)robot_id << 0x10);
      }
    }
    else {
      rc = 0x17;
    }
  }
  return rc;
}


