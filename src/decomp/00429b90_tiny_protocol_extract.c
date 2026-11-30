/* 00429b90 tiny_protocol_extract */
#define k_tiny_proto_header_len 0x11
#define k_tiny_proto_max_payload 0x200
#define k_tiny_proto_frame_head 0x5a

undefined4 tiny_protocol_extract(int ctx)

{
  int status;
  void *payload;
  short got_len;
  undefined1 next_state;
  int check_ret;
  ushort payload_len;
  int fifo;
  undefined1 hdr_buf [4];
  unsigned char __pad16[16]; unsigned char __frame[16];
/* 16-bit word view of the 4-byte tiny-protocol header: version/flags and
   the low 12 bits hold the payload length. */
#define hdr_words (*( ushort (*)[4] )( __frame + 0 ))
  fifo = ctx + 8;
  status = fifo_s_isempty(fifo);
  if (status != 0) {
    return 0x16;
  }
  status = 0;
  do {
    switch(*(undefined1 *)(ctx + 0x48)) {
    case 0:
      while (status = fifo_s_isempty(fifo), status == 0) {
        status = fifo_s_preread(fifo,0);
        next_state = 1;
        if (status == k_tiny_proto_frame_head) goto LAB_00429e7c;
        fifo_s_get(fifo);
        g_tiny_protocol_skip_count = g_tiny_protocol_skip_count + 1;
      }
      status = 6;
      goto LAB_00429e5c;
    case 1:
      check_ret = fifo_s_prereads(fifo,hdr_buf,0,4);
      status = 7;
      if (check_ret == 4) {
        protocol_get_ver_datalen(hdr_words,hdr_buf);
        payload_len = hdr_words[0] & 0xfff;
        if (k_tiny_proto_max_payload < payload_len) {
LAB_00429ca0:
          status = 8;
          goto LAB_00429d14;
        }
        if ((hdr_words[0]._0_1_ & 0xf0) != 0x10) {
          if (((hdr_words[0] & 0xf000) == 0) &&
             (got_len = protocol_hist_pack_head_tail_size(hdr_buf), got_len != 0)) {
            *(ushort *)(ctx + 0x3e) = payload_len + k_tiny_proto_header_len;
            *(short_u *)(ctx + 0x3c) = k_tiny_proto_header_len - got_len;
            status = 0x1b;
            goto LAB_00429d14;
          }
          goto LAB_00429ca0;
        }
        status = verify_crc8(hdr_buf,4);
        if (status != 1) goto LAB_00429ca0;
        *(ushort *)(ctx + 0x3e) = payload_len + k_tiny_proto_header_len;
        *(undefined2 *)(ctx + 0x3c) = 0;
        status = 0;
      }
      else {
LAB_00429d14:
        if (status != 0x1b) {
          if (status != 8) break;
          g_tiny_protocol_bad_count = g_tiny_protocol_bad_count + 1;
          fifo_s_get(fifo);
          *(undefined1 *)(ctx + 0x48) = 0;
          goto LAB_00429e5c;
        }
      }
      *(undefined1 *)(ctx + 0x48) = 2;
      payload = (void *)protocol_port_zalloc(*(undefined2 *)(ctx + 0x3e));
      *(void **)(ctx + 0x38) = payload;
      if (payload == (void *)0x0) {
        return 0xf;
      }
      memset(payload,0,(uint)*(ushort *)(ctx + 0x3c));
      break;
    case 2:
      if (*(int_u *)(ctx + 0x38) == 0) {
        return 0x13;
      }
      got_len = fifo_s_gets(fifo,*(int_u *)(ctx + 0x38) + (uint)*(ushort *)(ctx + 0x3c),
                          (uint)*(ushort *)(ctx + 0x3e) - (uint)*(ushort *)(ctx + 0x3c));
      payload_len = got_len + *(short_u *)(ctx + 0x3c);
      *(ushort *)(ctx + 0x3c) = payload_len;
      next_state = 3;
      if (payload_len < *(ushort *)(ctx + 0x3e)) {
        return 7;
      }
LAB_00429e7c:
      *(undefined1 *)(ctx + 0x48) = next_state;
      goto LAB_00429e84;
    case 3:
      check_ret = verify_crc16(*(undefined4 *)(ctx + 0x38),*(undefined2 *)(ctx + 0x3e));
      if ((check_ret == 0) && (check_ret = protocol_hist_pack_verify(ctx), check_ret != 0)) {
        g_tiny_protocol_good_count = g_tiny_protocol_good_count + 1;
        *(undefined2 *)(ctx + 0x3c) = 0;
        *(undefined2 *)(ctx + 0x3e) = 0;
        protocol_port_free(*(undefined4 *)(ctx + 0x38));
        *(undefined1 *)(ctx + 0x48) = 0;
      }
      else {
        *(undefined1 *)(ctx + 0x48) = 4;
      }
      break;
    case 4:
      g_tiny_protocol_handled_count = g_tiny_protocol_handled_count + 1;
      tiny_protocol_handler(*(undefined4 *)(ctx + 0x38),*(undefined2 *)(ctx + 0x3e));
      protocol_port_free(*(undefined4 *)(ctx + 0x38));
      *(undefined1 *)(ctx + 0x48) = 0;
LAB_00429e84:
      status = 0;
      goto LAB_00429e5c;
    }
    if (status == 7) {
      return 7;
    }
    if (status == 0x13) {
      return 0x13;
    }
LAB_00429e5c:
    if (status == 6) {
      return 6;
    }
  } while( true );
}


