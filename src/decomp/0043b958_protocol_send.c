/* 0043b958 protocol_send */
/* Renamed: param_1 -> cfg, param_2 -> cmd_id, param_3 -> data, param_4 -> data_len, uVar1 -> tmp_u8, uVar2 -> tmp_u8_b, uVar3 -> cmd_hi, bVar4 -> len_mid ... */
#define k_protocol_magic_byte 0x5a
#define k_protocol_max_payload 0x200
#define k_protocol_send_hdr_size 0x2c

/* Callback fields of v0 send sessions are sometimes left uninitialized by
   callers, so a raw stack value can land in a node and be called later.
   Keep only pointers that really point into .text; anything else -> 0. */
static int text_cb(int v)
{
  return ((uint)v - 0x400000u < (uint)&__gold_rodata - 0x400000u) ? v : 0;
}

undefined4 protocol_send(short_u *cfg,uint cmd_id,ushort *data,uint data_len)

{
  undefined1 tmp_u8;
  undefined1 tmp_u8_b;
  undefined1 cmd_hi;
  byte len_mid;
  int rc;
  int_u *p_node;
  int tmp_len;
  undefined1 len_lo;
  undefined4 result;
  ushort seq;
  int_u *pack;
  undefined1 route_info [8];
  int_u *send_obj;
  unsigned char __pad16[16]; unsigned char __frame[240];
#define module_info (*( undefined1 * )( __frame + 0 )) /* was local_34 */
#define module_info_words (*( undefined4 (*)[2] )( __frame + 4 )) /* was local_30 */
  undefined1 module_info_hi;

  send_obj = (int_u *)0x0;
  if (k_protocol_max_payload < data_len) {
    return 0x1f;
  }
  protocol_get_local_module_info(module_info_words);
  rc = protocol_port_get_send_object_with_callback
                    ((uint)(ushort)cfg[1] << 0x10,module_info_words[0],cmd_id & 0xffff,&send_obj,
                     route_info);
  if (rc != 0) {
    return 0x17;
  }
  if (*cfg == 1) {
    rc = 0x11;
  }
  else {
    if (*cfg != 0) {
      return 0xf;
    }
    rc = protocol_hist_pack_head_tail_size();
    if (rc == 0) {
      return 0xf;
    }
  }
  rc = data_len + k_protocol_send_hdr_size + rc;
  if ((rc == 0) || (p_node = (int_u *)protocol_port_zalloc(rc), p_node == (int_u *)0x0)) {
    return 0xf;
  }
  pack = p_node + 0xb;
  if ((*(uint *)(cfg + 4) & 0x800000) == 0) {
    pthread_mutex_lock((pthread_mutex_t *)(send_obj + 7));
    seq = *(ushort *)(send_obj + 5);
    *(ushort *)(send_obj + 5) = seq + 1;
    pthread_mutex_unlock((pthread_mutex_t *)(send_obj + 7));
  }
  else {
    seq = *data >> 8 | *data << 8;
  }
  len_lo = (undefined1)data_len;
  len_mid = (byte)(data_len >> 8);
  tmp_u8_b = (undefined1)(seq >> 8);
  cmd_hi = (undefined1)((cmd_id & 0xffff) >> 8);
  if (*cfg == 1) {
    protocol_get_local_module_info(&module_info);
    *(undefined1 *)(p_node + 0xb) = k_protocol_magic_byte;
    *(byte *)((int)p_node + 0x2d) = (char)*cfg << 4 | len_mid & 0xf;
    *(undefined1 *)((int)p_node + 0x2e) = len_lo;
    *(undefined1 *)(p_node + 0xc) = *(undefined1 *)(cfg + 2);
    *(undefined1 *)((int)p_node + 0x31) = *(undefined1 *)((int)cfg + 5);
    *(undefined1 *)(p_node + 0xd) = module_info;
    *(undefined1 *)((int)p_node + 0x35) = module_info_hi;
    *(undefined1 *)((int)p_node + 0x32) = *(undefined1 *)(cfg + 1);
    *(undefined1 *)((int)p_node + 0x33) = *(undefined1 *)((int)cfg + 3);
    *(undefined1 *)(p_node + 0xe) = *(undefined1 *)((int)cfg + 9);
    *(char *)((int)p_node + 0x39) = (char)cmd_id;
    *(char *)((int)p_node + 0x36) = (char)seq;
    tmp_u8 = *(undefined1 *)((int)p_node + 0x2d);
    *(undefined1 *)((int)p_node + 0x37) = tmp_u8_b;
    *(undefined1 *)((int)p_node + 0x2d) = len_lo;
    *(undefined1 *)((int)p_node + 0x3a) = cmd_hi;
    *(undefined1 *)((int)p_node + 0x2e) = tmp_u8;
    memcpy((void *)((int)p_node + 0x3b),data,data_len);
    if (((cfg[4] & 7U) != 0) &&
       (tmp_len = protocol_encrypt((int)p_node + 0x39,(int)p_node + 0x39,data_len + 2), tmp_len == 0x19))
    {
      *(byte *)(p_node + 0xe) = *(byte *)(p_node + 0xe) & 0xf8;
    }
    append_crc8(pack,4);
    tmp_len = data_len + 0x11;
  }
  else {
    if (*cfg != 0) {
      result = 0x1c;
      *(ushort *)((int)p_node + 0xe) = seq;
      goto LAB_0043bd28;
    }
    protocol_get_local_module_info(&module_info);
    *(undefined1 *)(p_node + 0xb) = k_protocol_magic_byte;
    *(byte *)((int)p_node + 0x2d) = len_mid & 0xf;
    *(undefined1 *)((int)p_node + 0x2e) = len_lo;
    *(undefined1 *)((int)p_node + 0x31) = *(undefined1 *)(cfg + 2);
    *(undefined1 *)((int)p_node + 0x32) = *(undefined1 *)((int)cfg + 5);
    *(undefined1 *)((int)p_node + 0x33) = *(undefined1 *)(cfg + 1);
    len_mid = (byte)*(undefined4 *)cfg & 0xe0;
    *(byte *)(p_node + 0xd) = *(byte *)(p_node + 0xd) & 0x1f | len_mid;
    *(byte *)(p_node + 0xd) = len_mid | (byte)*(undefined4 *)cfg & 0x1f;
    *(undefined1 *)((int)p_node + 0x35) = module_info;
    *(byte *)((int)p_node + 0x36) = *(byte *)((int)p_node + 0x36) & 0x1f | (byte)_local_34 & 0xe0;
    *(byte *)((int)p_node + 0x36) = (byte)_local_34;
    *(char *)((int)p_node + 0x37) = (char)cmd_id;
    *(char *)((int)p_node + 0x2f) = (char)seq;
    tmp_u8 = *(undefined1 *)((int)p_node + 0x2d);
    *(undefined1 *)(p_node + 0xc) = tmp_u8_b;
    *(undefined1 *)((int)p_node + 0x2d) = len_lo;
    *(undefined1 *)(p_node + 0xe) = cmd_hi;
    *(undefined1 *)((int)p_node + 0x2e) = tmp_u8;
    memcpy((void *)((int)p_node + 0x3a),data,data_len);
    append_crc8(pack,0xe);
    tmp_len = data_len + 0x10;
  }
  append_crc16(pack,tmp_len);
  *(ushort *)((int)p_node + 0xe) = seq;
  result = 0;
LAB_0043bd28:
  p_node[2] = (int)pack;
  *(short_u *)(p_node + 3) = (short)rc + -k_protocol_send_hdr_size;
  tmp_u8_b = *(undefined1 *)(cfg + 4);
  p_node[7] = 0;
  *(undefined1 *)(p_node + 4) = tmp_u8_b;
  *(short_u *)((int)p_node + 0x1a) = cfg[3];
  *(undefined1 *)((int)p_node + 0x12) = 7;
  p_node[8] = text_cb(*(int_u *)(cfg + 6));
  p_node[9] = text_cb(*(int_u *)(cfg + 8));
  p_node[10] = text_cb(*(int_u *)(cfg + 10));
  memcpy((void *)((int)p_node + 0x13),route_info,7);
  *(undefined1 *)((int)p_node + 0x11) = 0;
  if (*cfg == 0) {
    *(undefined1 *)(p_node + 4) = 1;
  }
  pthread_mutex_lock((pthread_mutex_t *)(send_obj + 7));
  rc = *send_obj;
  *(int_u **)(rc + 4) = p_node;
  *p_node = rc;
  p_node[1] = (int)send_obj;
  *send_obj = (int)p_node;
  *(char *)((int)send_obj + 0x16) = *(char *)((int)send_obj + 0x16) + '\x01';
  pthread_mutex_unlock((pthread_mutex_t *)(send_obj + 7));
  protocol_add_send_node_callback(send_obj,(uint)(ushort)cfg[1] << 0x10);
  return result;
}


