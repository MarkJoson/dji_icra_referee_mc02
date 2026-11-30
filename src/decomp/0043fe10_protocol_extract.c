/* 0043fe10 protocol_extract */
/* Renamed: param_1 -> port, uVar1 -> tmp_u8, uVar2 -> hdr_word, cVar3 -> robot_type, cVar4 -> robot_id, iVar5 -> rc, __s -> pack_buf, sVar7 -> nread ... */
#define k_protocol_magic_byte 0x5a
#define k_protocol_max_payload 0x200

undefined4 protocol_extract(int port)

{
  undefined1 tmp_u8;
  undefined2 hdr_word;
  char robot_type;
  char robot_id;
  int rc;
  void *pack_buf;
  short nread;
  undefined1 next_state;
  int tmp_rc;
  ushort datalen;
  int pack_addr;
  int fifo;
  undefined1 hdr [4];
  unsigned char __pad16[16]; unsigned char __frame[65559];
#define hdr_b0 (*( char * )( __frame + 0 )) /* was local_44 */
#define hdr_b1 (*( char * )( __frame + 1 )) /* was local_43 */
#define hdr_w2 (*( undefined2 * )( __frame + 2 )) /* was local_42 */
#define route_key (*( undefined4 * )( __frame + 4 )) /* was local_40 */
#define route_flags (*( uint * )( __frame + 8 )) /* was local_3c */
#define tmp_field (*( undefined4 * )( __frame + 12 )) /* was local_38 */
#define tmp_len (*( undefined4 * )( __frame + 16 )) /* was local_34 */
#define module_info (*( undefined2 * )( __frame + 20 )) /* was local_30 */

  fifo = port + 8;
  rc = fifo_s_isempty(fifo);
  if (rc != 0) {
    return 0x16;
  }
  rc = 0;
  do {
    switch(*(undefined1 *)(port + 0x48)) {
    case 0:
      while (rc = fifo_s_isempty(fifo), rc == 0) {
        rc = fifo_s_preread(fifo,0);
        next_state = 1;
        if (rc == k_protocol_magic_byte) goto LAB_00440410;
        fifo_s_get(fifo);
        head_fail_num = head_fail_num + 1;
      }
      rc = 6;
      goto LAB_004403ec;
    case 1:
      tmp_rc = fifo_s_prereads(fifo,hdr,0,4);
      rc = 7;
      if (tmp_rc == 4) {
        protocol_get_ver_datalen(&tmp_field,hdr);
        datalen = tmp_field._0_2_ & 0xfff;
        if (k_protocol_max_payload < datalen) {
LAB_0043ff24:
          rc = 8;
          goto LAB_0043ff98;
        }
        if ((tmp_field._0_1_ & 0xf0) != 0x10) {
          if (((tmp_field & 0xf0000000) == 0) &&
             (nread = protocol_hist_pack_head_tail_size(hdr), nread != 0)) {
            *(ushort *)(port + 0x3e) = datalen + 0x11;
            *(short_u *)(port + 0x3c) = 0x11 - nread;
            rc = 0x1b;
            goto LAB_0043ff98;
          }
          goto LAB_0043ff24;
        }
        rc = verify_crc8(hdr,4);
        if (rc != 1) goto LAB_0043ff24;
        *(ushort *)(port + 0x3e) = datalen + 0x11;
        *(undefined2 *)(port + 0x3c) = 0;
        rc = 0;
      }
      else {
LAB_0043ff98:
        if (rc != 0x1b) {
          if (rc != 8) break;
          unpack_crc8_fail_num = unpack_crc8_fail_num + 1;
          fifo_s_get(fifo);
          *(undefined1 *)(port + 0x48) = 0;
          goto LAB_004403ec;
        }
      }
      *(undefined1 *)(port + 0x48) = 2;
      pack_buf = (void *)protocol_port_zalloc(*(undefined2 *)(port + 0x3e));
      *(void **)(port + 0x38) = pack_buf;
      if (pack_buf == (void *)0x0) {
        return 0xf;
      }
      memset(pack_buf,0,(uint)*(ushort *)(port + 0x3c));
      break;
    case 2:
      if (*(int_u *)(port + 0x38) == 0) {
        return 0x13;
      }
      nread = fifo_s_gets(fifo,*(int_u *)(port + 0x38) + (uint)*(ushort *)(port + 0x3c),
                          (uint)*(ushort *)(port + 0x3e) - (uint)*(ushort *)(port + 0x3c));
      datalen = nread + *(short_u *)(port + 0x3c);
      *(ushort *)(port + 0x3c) = datalen;
      next_state = 3;
      if (datalen < *(ushort *)(port + 0x3e)) {
        return 7;
      }
LAB_00440410:
      *(undefined1 *)(port + 0x48) = next_state;
      rc = 0;
      goto LAB_004403ec;
    case 3:
      tmp_rc = verify_crc16(*(undefined4 *)(port + 0x38),*(undefined2 *)(port + 0x3e));
      if ((tmp_rc == 0) && (tmp_rc = protocol_hist_pack_verify(port), tmp_rc != 0)) {
        *(undefined2 *)(port + 0x3c) = 0;
        unpack_crc16_fail_num = unpack_crc16_fail_num + 1;
        *(undefined2 *)(port + 0x3e) = 0;
        goto LAB_004403c8;
      }
      *(undefined1 *)(port + 0x48) = 4;
      break;
    case 4:
      unpack_success_num = unpack_success_num + 1;
      protocol_get_pack_desc(*(undefined4 *)(port + 0x38),hdr);
      robot_id = hdr_b1;
      robot_type = hdr_b0;
      protocol_get_local_robo_info(&tmp_field);
      if (((tmp_field._0_1_ == robot_type) || (rc = 9, robot_type == -1)) &&
         ((tmp_field._1_1_ == robot_id || (rc = 10, robot_id == -1)))) {
        protocol_user_update_dynamic_router
                  (route_key,*(undefined4 *)(port + 0x41),
                   ((uint)*(byte *)(port + 0x47) |
                   (uint)*(byte *)(port + 0x46) << 8 | (uint)*(byte *)(port + 0x45) << 0x10)
                   << 8,route_flags >> 8 & 0xffff);
        module_info = hdr_w2;
        protocol_get_local_module_info(&tmp_field);
        tmp_rc = memcmp(&module_info,&tmp_field,2);
        rc = 0;
        if (tmp_rc != 0) {
          if (module_info._0_1_ != -1) {
            rc = 0xc;
            if (tmp_field._0_1_ != module_info._0_1_) goto LAB_004401c8;
          }
          if (((((byte)module_info & 0xe0) == 0xe0) ||
              (rc = 0xc, (((byte)module_info ^ tmp_field._1_1_) & 0xe0) == 0)) &&
             (rc = 0xb, ((byte)module_info & 0x1f) != 0x1f)) {
            rc = 0xc - (uint)((((byte)module_info ^ tmp_field._1_1_) & 0x1f) == 0);
          }
        }
LAB_004401c8:
        if (rc - 0xbU < 2) {
          pack_addr = *(int_u *)(port + 0x38);
          next_state = *(undefined1 *)(port + 0x41);
          tmp_len = 0;
          tmp_field = 0;
          tmp_rc = protocol_get_pack_length(pack_addr,&tmp_len,&tmp_field);
          if (tmp_rc == 0) {
            protocol_pack_forward(pack_addr + tmp_field,tmp_len,next_state);
          }
          if (rc == 0xb) {
LAB_00440230:
            protocol_hist_tsfm_to_new_v(*(undefined4 *)(port + 0x38));
            tmp_rc = *(int_u *)(port + 0x38);
            if ((route_flags & 0x80000000) == 0) {
              protocol_get_ver_datalen(&tmp_field,tmp_rc);
              if ((*(byte *)(tmp_rc + 0xc) & 0x60) == 0x20) {
                protocol_pack_ack_send(tmp_rc);
              }
              if ((*(byte *)(tmp_rc + 0xc) & 7) != 0) {
                protocol_decrypt(tmp_rc + 0xd,tmp_rc + 0xd,(tmp_field._0_2_ & 0xfff) + 2);
              }
              hdr_word = *(undefined2 *)(tmp_rc + 1);
              *(char *)(tmp_rc + 1) = (char)hdr_word;
              next_state = *(undefined1 *)(tmp_rc + 10);
              *(char *)(tmp_rc + 2) = (char)((ushort)hdr_word >> 8);
              *(undefined1 *)(tmp_rc + 10) = *(undefined1 *)(tmp_rc + 0xb);
              tmp_u8 = *(undefined1 *)(tmp_rc + 0xd);
              *(undefined1 *)(tmp_rc + 0xb) = next_state;
              *(undefined1 *)(tmp_rc + 0xd) = *(undefined1 *)(tmp_rc + 0xe);
              *(undefined1 *)(tmp_rc + 0xe) = tmp_u8;
              protocol_port_cmd_handler(tmp_rc);
              protocol_link_test_pack_handle(*(undefined4 *)(port + 0x38));
            }
            else {
              protocol_get_ver_datalen(&tmp_len,tmp_rc);
              if ((*(byte *)(tmp_rc + 0xc) & 7) != 0) {
                protocol_decrypt(tmp_rc + 0xd,tmp_rc + 0xd,(tmp_len._0_2_ & 0xfff) + 2);
              }
              tmp_field = CONCAT13(*(undefined1 *)(tmp_rc + 0xf),
                                  CONCAT12(*(undefined1 *)(tmp_rc + 0x10),tmp_field._2_2_));
              tmp_field = CONCAT22(tmp_field._0_2_ >> 8 | tmp_field._0_2_ << 8,tmp_field._2_2_);
              protocol_remove_resend_node((uint)*(ushort *)(tmp_rc + 8) << 0x10);
            }
          }
        }
        else if (rc == 0) goto LAB_00440230;
      }
LAB_004403c8:
      protocol_port_free(*(undefined4 *)(port + 0x38));
      *(undefined1 *)(port + 0x48) = 0;
    }
    if (rc == 7) {
      return 7;
    }
    if (rc == 0x13) {
      return 0x13;
    }
LAB_004403ec:
    if (rc == 6) {
      return 6;
    }
  } while( true );
}


