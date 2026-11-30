/* Cluster: protocol_core
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00413b50_protocol_send_server BYTES=808 SHA256=54cd9fd019ff2627bbb2260e795ab405e646aa656614f0351f9219cd1f3a770f ===== */
/* 00413b50 protocol_send_server */

/* file-local module constant */
#define k_module_server_id 0x20 /* module-online bit for the server link */

void protocol_send_server
               (undefined1 attr0,undefined2 attr1,undefined1 attr2,undefined1 attr3,
               undefined2 cmd_id,undefined4 packet_data,undefined4 packet_len)

{
  int call_rv;
  undefined1 sendcfg_req_buf [24];
  
  call_rv = RobotState_ModuleIsOnLine(k_module_server_id);
  if (call_rv != 0) {
    call_rv = RobotCfgTab_GetValid();
    if (call_rv != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,0x80,0,0);
      protocol_sendcfg_attr(sendcfg_req_buf,attr0,attr1,attr2,attr3);
      protocol_sendcfg_version(sendcfg_req_buf,1);
      protocol_send(sendcfg_req_buf,cmd_id,packet_data,packet_len);
    }
  }
  return;
}



/* ===== UNIT END 00413b50_protocol_send_server ===== */
/* ===== UNIT BEGIN 00429b90_tiny_protocol_extract BYTES=4234 SHA256=a9227aadf9866d00adadae78c8135c61fafed14b55111859aa55535f252491ae ===== */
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



/* ===== UNIT END 00429b90_tiny_protocol_extract ===== */
/* ===== UNIT BEGIN 0043aa90_protocol_link_test_start BYTES=1633 SHA256=68100f4d87bb3a9cd9c29e253da1dd06e22a8a5fb9b6658a25a7259aa9119d88 ===== */
/* 0043aa90 protocol_link_test_start */
/* Renamed: param_1 -> robot_addr, param_2 -> send_count, param_3 -> period, param_4 -> timeout, param_5 -> resend_limit, puVar1 -> prev_tail, __s -> link_test, local_res0 -> target_id */

undefined4 *
protocol_link_test_start
          (undefined4 robot_addr,uint send_count,undefined4 period,undefined4 timeout,byte resend_limit)

{
  undefined *prev_tail;
  undefined4 *link_test;
  undefined2 target_id;
  
  pthread_mutex_init((pthread_mutex_t *)debug_mutex,(pthread_mutexattr_t *)0x0);
  link_test = (undefined4 *)protocol_port_zalloc(0x50);
  if (link_test == (undefined4 *)0x0) {
    link_test = (undefined4 *)0x0;
  }
  else {
    memset(link_test,0,0x50);
    target_id = (undefined2)((uint)robot_addr >> 0x10);
    *(undefined2 *)(link_test + 3) = target_id;
    *(byte *)(link_test + 7) = resend_limit;
    link_test[2] = g_protocol_link_test_id;
    link_test[6] = send_count;
    link_test[4] = period;
    link_test[5] = timeout;
    g_protocol_link_test_id = g_protocol_link_test_id + 1;
    link_test[0x12] = link_test + 0x12;
    link_test[0x13] = link_test + 0x12;
    if (5 < resend_limit) {
      *(undefined1 *)(link_test + 7) = 5;
    }
    if (0x100 < send_count) {
      link_test[6] = 0x100;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    prev_tail = p_protocol_link_test_list_tail;
    p_protocol_link_test_list_tail = (undefined *)link_test;
    *link_test = &p_protocol_link_test_list;
    link_test[1] = prev_tail;
    *(undefined4 **)prev_tail = link_test;
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
  }
  return link_test;
}



/* ===== UNIT END 0043aa90_protocol_link_test_start ===== */
/* ===== UNIT BEGIN 0043abac_protocol_debug_process BYTES=2648 SHA256=c41690a004752a40a038d28b10dc7c8cae822abc0c5aefc7f5ccbd444fc0f604 ===== */
/* 0043abac protocol_debug_process */
/* Renamed: puVar1 -> now_ms, puVar2 -> resend_node, puVar3 -> prev, puVar4 -> tail, ppuVar5 -> resend, ppuVar6 -> node, ppuVar7 -> next_node, ppuVar8 -> next_resend ... */

void protocol_debug_process(void)

{
  undefined *now_ms;
  undefined4 *resend_node;
  undefined *prev;
  undefined4 *tail;
  undefined **resend;
  undefined **node;
  undefined **next_node;
  undefined **next_resend;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[275];
#define sendcfg_flags (*( undefined1 * )( __frame + 0 )) /* was local_38 */
#define sendcfg_field (*( undefined4 * )( __frame + 1 )) /* was local_37 */

  undefined *sendcfg_time;
  undefined *sendcfg_robot;
  
  now_ms = (undefined *)protocol_port_get_time();
  node = (undefined **)p_protocol_link_test_list;
  next_node = *(undefined ***)p_protocol_link_test_list;
  while (node != &p_protocol_link_test_list) {
    if (((node[9] < node[4]) && (node[5] < now_ms + -(int)node[8])) &&
       (node[0xf] < (undefined *)0x32)) {
      resend_node = (undefined4 *)protocol_port_zalloc(0x10);
      prev = node[9];
      resend_node[3] = now_ms;
      resend_node[2] = prev;
      tail = (undefined4 *)node[0x13];
      node[0x13] = (undefined *)resend_node;
      resend_node[1] = tail;
      *resend_node = node + 0x12;
      *tail = resend_node;
      sendcfg_flags = 0;
      sendcfg_field = resend_node[2];
      sendcfg_robot = node[2];
      sendcfg_time = now_ms;
      protocol_sendcfg_receiver
                (sendcfg_buf,*(undefined1 *)(node + 3),(uint)node[3] >> 0x15 & 7,
                 (uint)node[3] >> 0x10 & 0x1f);
      protocol_sendcfg_version(sendcfg_buf,1);
      protocol_sendcfg_attr(sendcfg_buf,*(undefined1 *)(node + 7),500,1,0);
      protocol_send(sendcfg_buf,0x103,&sendcfg_flags,node[6] + 0xe);
      node[8] = now_ms;
      node[9] = node[9] + 1;
      node[0xf] = node[0xf] + 1;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    resend = (undefined **)node[0x12];
    next_resend = *(undefined ***)node[0x12];
    while (resend != node + 0x12) {
      if (2000 < (uint)((int)now_ms - (int)resend[3])) {
        resend_node = (undefined4 *)resend[1];
        prev = *resend;
        *(undefined4 **)(prev + 4) = resend_node;
        *resend_node = prev;
        protocol_port_free();
        node[0xc] = node[0xc] + 1;
        node[0xf] = node[0xf] + -1;
      }
      resend = next_resend;
      next_resend = (undefined **)*next_resend;
    }
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
    node = next_node;
    next_node = (undefined **)*next_node;
  }
  return;
}



/* ===== UNIT END 0043abac_protocol_debug_process ===== */
/* ===== UNIT BEGIN 0043adcc_protocol_link_test_get_results BYTES=191 SHA256=0ef9b2c3f7d9d8f4786225a7a40213e328c3444d98f8a388e4d66709f78e8dfa ===== */
/* 0043adcc protocol_link_test_get_results */
/* Renamed: param_1 -> dst, param_2 -> src */

void protocol_link_test_get_results(void *dst,void *src)

{
  memcpy(dst,src,0x50);
  return;
}



/* ===== UNIT END 0043adcc_protocol_link_test_get_results ===== */
/* ===== UNIT BEGIN 0043adec_protocol_link_test_relase BYTES=878 SHA256=62a9770d26247c52a64f7a014fac8fde5337c05820052dd535c19fc852664dd8 ===== */
/* 0043adec protocol_link_test_relase */
/* Renamed: param_1 -> target, ppuVar1 -> node, ppuVar4 -> next_node, puVar2 -> next_link, puVar3 -> prev_link */

void protocol_link_test_relase(undefined **target)

{
  undefined **node;
  undefined4 *next_link;
  undefined *prev_link;
  undefined **next_node;
  
  node = (undefined **)p_protocol_link_test_list;
  next_node = *(undefined ***)p_protocol_link_test_list;
  while (node != &p_protocol_link_test_list) {
    if (node == target) {
      pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
      prev_link = *target;
      next_link = (undefined4 *)target[1];
      *(undefined4 **)(prev_link + 4) = next_link;
      *next_link = prev_link;
      pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
      protocol_port_free(target);
    }
    node = next_node;
    next_node = (undefined **)*next_node;
  }
  return;
}



/* ===== UNIT END 0043adec_protocol_link_test_relase ===== */
/* ===== UNIT BEGIN 0043ae88_protocol_link_test_pack_handle BYTES=3640 SHA256=2bfa97c4ef2770365ea9b33eb8423df1e0c568bd2f4768810ec8ffcd5ecd6463 ===== */
/* 0043ae88 protocol_link_test_pack_handle */
/* Renamed: param_1 -> pack, bVar1 -> tmp_byte, bVar3 -> found, bVar8 -> tmp_u8, iVar4 -> now_ms, uVar5 -> avg_total, uVar6 -> avg_count, puVar7 -> next_link ... */
#define k_link_test_cmd_0x103 0x103
#define k_link_test_cmd_0x104 0x104
#define k_link_test_cmd_0x105 0x105
#define k_link_test_cmd_0x106 0x106

void protocol_link_test_pack_handle(int pack)

{
  byte tmp_byte;
  short cmd_id;
  bool found;
  int now_ms;
  undefined4 avg_total;
  undefined4 avg_count;
  undefined4 *next_link;
  byte tmp_u8;
  undefined **test;
  undefined **resend;
  undefined **next_resend;
  undefined *scratch_ptr;
  undefined1 sendcfg_buf [24];
  
  cmd_id = *(short_u *)(pack + 0xd);
  if (cmd_id == k_link_test_cmd_0x104) {
    resend = *(undefined ***)p_protocol_link_test_list;
    test = (undefined **)p_protocol_link_test_list;
    while (next_resend = resend, test != &p_protocol_link_test_list) {
      if (test[2] == *(undefined **)(pack + 0x18)) {
        found = false;
        resend = (undefined **)test[0x12];
        next_resend = *(undefined ***)test[0x12];
        while (resend != test + 0x12) {
          if (resend[2] == *(undefined **)(pack + 0x10)) {
            scratch_ptr = test[0x10];
            test[0xd] = test[0xd] + *(byte *)(pack + 0xf);
            test[0xb] = test[0xb] + 1;
            test[0xf] = test[0xf] + -1;
            now_ms = protocol_port_get_time();
            test[0x10] = scratch_ptr + (now_ms - *(int_u *)(pack + 0x14));
            avg_total = __floatunsisf();
            avg_count = __floatunsisf(test[0xb]);
            scratch_ptr = (undefined *)__divsf3(avg_total,avg_count);
            test[0x11] = scratch_ptr;
            pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
            scratch_ptr = *resend;
            next_link = (undefined4 *)resend[1];
            *(undefined4 **)(scratch_ptr + 4) = next_link;
            *next_link = scratch_ptr;
            pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
            protocol_port_free(resend);
            found = true;
          }
          resend = next_resend;
          next_resend = (undefined **)*next_resend;
        }
        if (found) {
          return;
        }
        test[0xe] = test[0xe] + 1;
        return;
      }
      resend = (undefined **)*next_resend;
      test = next_resend;
    }
  }
  else {
    if (cmd_id == k_link_test_cmd_0x103) {
      tmp_u8 = *(byte *)(pack + 0x1c);
      protocol_sendcfg_receiver
                (sendcfg_buf,*(undefined1 *)(pack + 8),*(byte *)(pack + 9) >> 5,
                 *(byte *)(pack + 9) & 0x1f);
      protocol_sendcfg_version(sendcfg_buf,1);
      if (5 < tmp_u8) {
        tmp_u8 = 5;
      }
      protocol_sendcfg_attr(sendcfg_buf,tmp_u8,500,1,0);
      protocol_sendcfg_version(sendcfg_buf,*(byte *)(pack + 1) >> 4);
      tmp_u8 = *(byte *)(pack + 1);
      tmp_byte = *(byte *)(pack + 2);
      avg_total = k_link_test_cmd_0x104;
    }
    else {
      if (cmd_id != k_link_test_cmd_0x105) {
        return;
      }
      test_cnt = test_cnt + 1;
      protocol_sendcfg_receiver
                (sendcfg_buf,*(undefined1 *)(pack + 8),*(byte *)(pack + 9) >> 5,
                 *(byte *)(pack + 9) & 0x1f);
      protocol_sendcfg_version(sendcfg_buf,1);
      protocol_sendcfg_attr(sendcfg_buf,3,500,1,0);
      protocol_sendcfg_version(sendcfg_buf,*(byte *)(pack + 1) >> 4);
      tmp_u8 = *(byte *)(pack + 1);
      tmp_byte = *(byte *)(pack + 2);
      avg_total = k_link_test_cmd_0x106;
    }
    protocol_send(sendcfg_buf,avg_total,pack + 0xf,(uint)tmp_byte | (tmp_u8 & 0xf) << 8);
  }
  return;
}



/* ===== UNIT END 0043ae88_protocol_link_test_pack_handle ===== */
/* ===== UNIT BEGIN 0043b144_protocol_link_test_resend_flush_hook BYTES=838 SHA256=470f5e8781bc9664bc3db4ea41128d529867b4e0da20affbe44b6075163e6bff ===== */
/* 0043b144 protocol_link_test_resend_flush_hook */
/* Renamed: param_1 -> pack, iVar1 -> inner_pack, ppuVar2 -> node, ppuVar3 -> next_node */

void protocol_link_test_resend_flush_hook(int pack)

{
  int inner_pack;
  undefined **node;
  undefined **next_node;
  
  inner_pack = *(int_u *)(pack + 8);
  if (*(short_u *)(inner_pack + 0xd) == 0x104) {
    *(undefined1 *)(inner_pack + 0xf) = *(undefined1 *)(pack + 0x11);
    return;
  }
  if (*(short_u *)(inner_pack + 0xd) == 0x103) {
    node = (undefined **)p_protocol_link_test_list;
    next_node = *(undefined ***)p_protocol_link_test_list;
    while (node != &p_protocol_link_test_list) {
      if (node[2] == *(undefined **)(inner_pack + 0x18)) {
        node[10] = node[10] + 1;
      }
      node = next_node;
      next_node = (undefined **)*next_node;
    }
  }
  return;
}



/* ===== UNIT END 0043b144_protocol_link_test_resend_flush_hook ===== */
/* ===== UNIT BEGIN 0043b1e0_protocol_hist_pack_head_tail_size BYTES=123 SHA256=398fcbc5bfa15f90eb2c27e0f8b101aa698b7f347f3430719e36bdab56cdf33d ===== */
/* 0043b1e0 protocol_hist_pack_head_tail_size */

undefined4 protocol_hist_pack_head_tail_size(void)

{
  return 0x10;
}



/* ===== UNIT END 0043b1e0_protocol_hist_pack_head_tail_size ===== */
/* ===== UNIT BEGIN 0043b1e8_protocol_hist_pack_verify BYTES=448 SHA256=1dc9662c444e2db0569955a78e95f5ec9c7ef03583d120c857d916ec53d75381 ===== */
/* 0043b1e8 protocol_hist_pack_verify */
/* Renamed: param_1 -> pack, iVar1 -> crc_ok, uVar2 -> err */

undefined4 protocol_hist_pack_verify(int pack)

{
  int crc_ok;
  undefined4 err;
  
  crc_ok = verify_crc8(*(int_u *)(pack + 0x38) + 1,0xe);
  err = 0x1d;
  if (crc_ok != 0) {
    crc_ok = verify_crc16(*(int_u *)(pack + 0x38) + 1,*(ushort *)(pack + 0x3e) - 1);
    err = 0x1e;
    if (crc_ok != 0) {
      err = 0;
    }
  }
  return err;
}



/* ===== UNIT END 0043b1e8_protocol_hist_pack_verify ===== */
/* ===== UNIT BEGIN 0043b244_protocol_get_ver_datalen BYTES=323 SHA256=185a4644d6b9a43f1103cc6bd465b0bbf1eae65259feeb85d359703b6ff12add ===== */
/* 0043b244 protocol_get_ver_datalen */
/* Renamed: param_1 -> ver_out, param_2 -> pack, uVar1 -> hdr_byte1 */

void protocol_get_ver_datalen(undefined1 *ver_out,int pack)

{
  undefined1 hdr_byte1;
  
  hdr_byte1 = *(undefined1 *)(pack + 1);
  *ver_out = *(undefined1 *)(pack + 2);
  ver_out[1] = hdr_byte1;
  return;
}



/* ===== UNIT END 0043b244_protocol_get_ver_datalen ===== */
/* ===== UNIT BEGIN 0043b268_protocol_hist_tsfm_to_new_v BYTES=1770 SHA256=00e4dfa0f85493f89667d44f7d07e113ac9961ef3a14b77a2a743ba6fa90f2b0 ===== */
/* 0043b268 protocol_hist_tsfm_to_new_v */
/* Renamed: param_1 -> pack, uVar1 -> datalen, sVar2 -> pack_len, local_20 -> old_hdr_word0, local_1c -> old_hdr_b4, local_1b -> old_hdr_b5, local_1a -> old_hdr_b6, local_19 -> old_hdr_b7 ... */

short protocol_hist_tsfm_to_new_v(undefined1 *pack)

{
  uint datalen;
  short pack_len;
  unsigned char __pad16[16]; unsigned char __frame[4111];
#define old_hdr_word0 (*( uint * )( __frame + 0 )) /* was local_20 */
#define old_hdr_b4 (*( undefined1 * )( __frame + 4 )) /* was local_1c */
#define old_hdr_b5 (*( undefined1 * )( __frame + 5 )) /* was local_1b */
#define old_hdr_b6 (*( undefined1 * )( __frame + 6 )) /* was local_1a */
#define old_hdr_b7 (*( undefined1 * )( __frame + 7 )) /* was local_19 */
#define old_hdr_word8 (*( undefined4 * )( __frame + 8 )) /* was local_18 */
#define old_hdr_b12 (*( undefined1 * )( __frame + 12 )) /* was local_14 */
#define datalen_field (*( ushort (*)[4] )( __frame + 16 )) /* was local_10 */

  pack_len = 0;
  if (pack[1] == 'Z') {
    memcpy(&old_hdr_word0,pack + 1,0xe);
    protocol_get_ver_datalen(datalen_field,&old_hdr_word0);
    *pack = old_hdr_word0._0_1_;
    datalen = old_hdr_word0 >> 8 & 0xfff;
    pack[2] = (char)datalen;
    pack[4] = old_hdr_b5;
    pack[5] = old_hdr_b6;
    pack[1] = (byte)(old_hdr_word0 >> 0x10) & 0xf0 | (byte)(datalen >> 8);
    pack[6] = old_hdr_b7;
    pack[7] = (byte)((old_hdr_word8 >> 0x1d) << 5) | (byte)(old_hdr_word8 >> 0x18) & 0x1f;
    pack[8] = old_hdr_word8._1_1_;
    pack[9] = (char)(old_hdr_word8 >> 8);
    pack[0xb] = old_hdr_b4;
    pack[0xe] = old_hdr_b12;
    pack[10] = (char)old_hdr_word0;
    pack[0xd] = (char)old_hdr_word8;
    pack[0xc] = 0;
    pack_len = (datalen_field[0] & 0xfff) + 0x11;
  }
  return pack_len;
}



/* ===== UNIT END 0043b268_protocol_hist_tsfm_to_new_v ===== */
/* ===== UNIT BEGIN 0043b378_protocol_hist_print_pack_info BYTES=468 SHA256=806199ef131201f79ce7f720ca3941c760c3b8c829c22d470cae40ddd2487b0e ===== */
/* 0043b378 protocol_hist_print_pack_info */
/* Renamed: param_1 -> pack_buf, param_2 -> pack, local_18 -> datalen_field */

void protocol_hist_print_pack_info(undefined4 pack_buf,int pack)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define datalen_field (*( ushort (*)[6] )( __frame + 0 )) /* was local_18 */
  protocol_get_ver_datalen(datalen_field);
  protocol_print_array(pack_buf,pack + 0xe,datalen_field[0] & 0xfff,"message body");
  return;
}



/* ===== UNIT END 0043b378_protocol_hist_print_pack_info ===== */
/* ===== UNIT BEGIN 0043b3c4_protocol_get_pack_robo_reciver BYTES=1355 SHA256=fb6a7cbf81069c4af68d2818c1e6b8888caade4c66abf1263da418b8ee5ec154 ===== */
/* 0043b3c4 protocol_get_pack_robo_reciver */
/* Renamed: param_1 -> pack, param_2 -> robot_out, param_3 -> module_out, bVar1 -> module_byte, bVar2 -> merged, local_18 -> ver_field */

undefined4 protocol_get_pack_robo_reciver(char *pack,char *robot_out,char *module_out)

{
  byte module_byte;
  byte merged;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ver_field (*( byte (*)[8] )( __frame + 0 )) /* was local_18 */
  if (*pack != 'Z') {
    if (pack[1] != 'Z') {
      return 1;
    }
    pack = pack + 1;
  }
  protocol_get_ver_datalen(ver_field,pack);
  if ((ver_field[0] & 0xf0) == 0x10) {
    if (robot_out != (char *)0x0) {
      *robot_out = pack[4];
      robot_out[1] = pack[5];
    }
    if (module_out == (char *)0x0) {
      return 0;
    }
    *module_out = pack[6];
    merged = module_out[1] & 0x1fU | pack[7] & 0xe0U;
    module_out[1] = merged;
    module_byte = pack[7];
  }
  else {
    if ((ver_field[0] & 0xf0) != 0) {
      return 0x1c;
    }
    if (robot_out != (char *)0x0) {
      *robot_out = pack[5];
      robot_out[1] = pack[6];
    }
    if (module_out == (char *)0x0) {
      return 0;
    }
    *module_out = pack[7];
    merged = module_out[1] & 0x1fU | pack[8] & 0xe0U;
    module_out[1] = merged;
    module_byte = pack[8];
  }
  module_out[1] = merged & 0xe0 | module_byte & 0x1f;
  return 0;
}



/* ===== UNIT END 0043b3c4_protocol_get_pack_robo_reciver ===== */
/* ===== UNIT BEGIN 0043b50c_protocol_get_pack_desc BYTES=1878 SHA256=a841c89f95a5950edf7ab051455fdd623dbaf8ecc272fe11b20a7b109a379cc4 ===== */
/* 0043b50c protocol_get_pack_desc */
/* Renamed: param_1 -> pack, param_2 -> desc_out, bVar1 -> tmp_byte, uVar2 -> hdr_word, uVar3 -> err, local_18 -> ver_field */

undefined4 protocol_get_pack_desc(char *pack,void *desc_out)

{
  byte tmp_byte;
  undefined2 hdr_word;
  undefined4 err;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define ver_field (*( ushort (*)[6] )( __frame + 0 )) /* was local_18 */
  memset(desc_out,0,0xf);
  if (*pack != 'Z') {
    if (pack[1] != 'Z') {
      return 1;
    }
    pack = pack + 1;
  }
  protocol_get_ver_datalen(ver_field,pack);
  if ((ver_field[0]._0_1_ & 0xf0) == 0x10) {
    memcpy(desc_out,pack,0xf);
    err = 0;
  }
  else {
    err = 0x1c;
    if ((ver_field[0] & 0xf000) == 0) {
      *(char *)((int)desc_out + 6) = pack[7];
      tmp_byte = pack[8];
      *(byte *)((int)desc_out + 7) = *(byte *)((int)desc_out + 7) & 0x1f | tmp_byte & 0xe0;
      *(byte *)((int)desc_out + 7) = tmp_byte & 0xe0 | pack[8] & 0x1fU;
      *(char *)((int)desc_out + 8) = pack[9];
      tmp_byte = pack[10];
      *(byte *)((int)desc_out + 9) = *(byte *)((int)desc_out + 9) & 0x1f | tmp_byte & 0xe0;
      *(byte *)((int)desc_out + 9) = tmp_byte & 0xe0 | pack[10] & 0x1fU;
      *(char *)((int)desc_out + 4) = pack[5];
      *(char *)((int)desc_out + 5) = pack[6];
      hdr_word = *(undefined2 *)(pack + 0xb);
      *(char *)((int)desc_out + 0xe) = (char)((ushort)hdr_word >> 8);
      *(char *)((int)desc_out + 0xd) = (char)hdr_word;
      *(byte *)((int)desc_out + 1) =
           *(byte *)((int)desc_out + 1) & 0xf0 | (byte)((ver_field[0] & 0xfff) >> 8);
      *(char *)((int)desc_out + 2) = (char)(ver_field[0] & 0xfff);
      hdr_word = *(undefined2 *)(pack + 3);
      *(char *)((int)desc_out + 10) = (char)hdr_word;
      *(char *)((int)desc_out + 0xb) = (char)((ushort)hdr_word >> 8);
      err = 0;
    }
  }
  return err;
}



/* ===== UNIT END 0043b50c_protocol_get_pack_desc ===== */
/* ===== UNIT BEGIN 0043b6b8_protocol_get_pack_length BYTES=677 SHA256=e4dee46dee4e039cfbe4b4783ffcfe09acf8469c7ab7d6f1b366d345ae35a892 ===== */
/* 0043b6b8 protocol_get_pack_length */
/* Renamed: param_1 -> pack, param_2 -> len_out, param_3 -> ver_out, local_18 -> ver_field */

undefined4 protocol_get_pack_length(char *pack,int_u *len_out,undefined4 *ver_out)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ver_field (*( ushort (*)[4] )( __frame + 0 )) /* was local_18 */
  if (*pack == 'Z') {
    protocol_get_ver_datalen(ver_field,pack);
    *len_out = (ver_field[0] & 0xfff) + 0x11;
    *ver_out = 0;
  }
  else {
    if (pack[1] != 'Z') {
      return 1;
    }
    protocol_get_ver_datalen(ver_field,pack + 1);
    *len_out = (ver_field[0] & 0xfff) + 0x10;
    *ver_out = 1;
  }
  return 0;
}



/* ===== UNIT END 0043b6b8_protocol_get_pack_length ===== */
/* ===== UNIT BEGIN 0043b760_protocol_local_init BYTES=568 SHA256=dd558a6797b3abe9805e6efa14099e632d418599dcc1e85b0035952153ec81de ===== */
/* 0043b760 protocol_local_init */
/* Renamed: param_1 -> robot_type, param_2 -> robot_id, param_3 -> module_type, param_4 -> module_attr_hi, param_5 -> module_attr_lo */

undefined4
protocol_local_init(undefined1 robot_type,undefined1 robot_id,undefined1 module_type,char module_attr_hi,
                   byte module_attr_lo)

{
  g_protocol_local_robot_type = robot_type;
  g_protocol_local_robot_id = robot_id;
  g_protocol_local_module_info._0_1_ = module_type;
  g_protocol_local_module_info._1_1_ = module_attr_hi << 5 | module_attr_lo & 0x1f;
  return 0;
}



/* ===== UNIT END 0043b760_protocol_local_init ===== */
/* ===== UNIT BEGIN 0043b79c_protocol_get_local_robo_info BYTES=315 SHA256=af4798666af632fee9b4836e5d22e521eeab96cbb31734d83e9be7a4cb1384eb ===== */
/* 0043b79c protocol_get_local_robo_info */
/* Renamed: param_1 -> info_out, uVar1 -> robot_id */

undefined4 protocol_get_local_robo_info(undefined1 *info_out)

{
  undefined1 robot_id;
  
  robot_id = g_protocol_local_robot_id;
  *info_out = g_protocol_local_robot_type;
  info_out[1] = robot_id;
  return 0;
}



/* ===== UNIT END 0043b79c_protocol_get_local_robo_info ===== */
/* ===== UNIT BEGIN 0043b7bc_protocol_get_local_module_info BYTES=444 SHA256=aa7fb57368bf59ac2ebf80e8eb45f1a62b414658d5b66c855de548d798f9cfea ===== */
/* 0043b7bc protocol_get_local_module_info */
/* Renamed: param_1 -> module_out, bVar1 -> attr_bits */

undefined4 protocol_get_local_module_info(undefined1 *module_out)

{
  byte attr_bits;
  
  *module_out = g_protocol_local_module_info._0_1_;
  attr_bits = (byte)g_protocol_local_module_info & 0xe0;
  module_out[1] = module_out[1] & 0x1f | attr_bits;
  module_out[1] = attr_bits | (byte)g_protocol_local_module_info & 0x1f;
  return 0;
}



/* ===== UNIT END 0043b7bc_protocol_get_local_module_info ===== */
/* ===== UNIT BEGIN 0043b800_protocol_print_array BYTES=86 SHA256=c689ff1f12027bfbe307a8a3bd5bb394cad843fcb9ebd7ebac483d0aa0e5a8a2 ===== */
/* 0043b800 protocol_print_array */

void protocol_print_array(void)

{
  return;
}



/* ===== UNIT END 0043b800_protocol_print_array ===== */
/* ===== UNIT BEGIN 0043b844_protocol_print_pack_info BYTES=198 SHA256=f36400e51de672ce553d314a7d477ffe643e701f5df19417953834475ea96a4f ===== */
/* 0043b844 protocol_print_pack_info */
/* Renamed: auStack_10 -> ver_buf */

void protocol_print_pack_info(void)

{
  undefined1 ver_buf [12];
  
  protocol_get_ver_datalen(ver_buf);
  return;
}



/* ===== UNIT END 0043b844_protocol_print_pack_info ===== */
/* ===== UNIT BEGIN 0043b870_protocol_sendcfg_receiver BYTES=613 SHA256=fe90097b92c68f83614210d9fefaa4e93d28f3c23e14ca176b0bfc3d0492a844 ===== */
/* 0043b870 protocol_sendcfg_receiver */
/* Renamed: param_1 -> cfg, param_2 -> robot_type, param_3 -> module_type, param_4 -> module_attr */

undefined4
protocol_sendcfg_receiver(undefined2 *cfg,undefined1 robot_type,char module_type,byte module_attr)

{
  *(undefined1 *)(cfg + 4) = 1;
  *(undefined1 *)(cfg + 1) = robot_type;
  *(byte *)((int)cfg + 3) = module_type << 5 | module_attr & 0x1f;
  *(undefined1 *)((int)cfg + 9) = 0;
  cfg[3] = 0;
  *cfg = 1;
  *(undefined4 *)(cfg + 6) = 0;
  *(undefined4 *)(cfg + 8) = 0;
  *(undefined4 *)(cfg + 10) = 0;
  protocol_get_local_robo_info(cfg + 2);
  return 0;
}



/* ===== UNIT END 0043b870_protocol_sendcfg_receiver ===== */
/* ===== UNIT BEGIN 0043b8cc_protocol_sendcfg_callback BYTES=219 SHA256=d4e33bb56b2d043f9e7c23da44369d8514681304efda74d9f518da6ee31f54c3 ===== */
/* 0043b8cc protocol_sendcfg_callback */
/* Renamed: param_1 -> cfg, param_2 -> callback */

undefined4 protocol_sendcfg_callback(int cfg,undefined4 callback)

{
  *(undefined4 *)(cfg + 0xc) = callback;
  return 0;
}



/* ===== UNIT END 0043b8cc_protocol_sendcfg_callback ===== */
/* ===== UNIT BEGIN 0043b8d8_protocol_sendcfg_hook BYTES=200 SHA256=71ed3c7032e7807f6235a5cfd5cf70882362ffe0fe235ffe57a53923f7d86a69 ===== */
/* 0043b8d8 protocol_sendcfg_hook */
/* Renamed: param_1 -> cfg, param_2 -> hook */

undefined4 protocol_sendcfg_hook(int cfg,undefined4 hook)

{
  *(undefined4 *)(cfg + 0x10) = hook;
  return 0;
}



/* ===== UNIT END 0043b8d8_protocol_sendcfg_hook ===== */
/* ===== UNIT BEGIN 0043b8e4_protocol_sendcfg_ack_callback BYTES=240 SHA256=716396c735ae63c751dbd69f56744bd6ea64b0d40a30cf971c1735331d465848 ===== */
/* 0043b8e4 protocol_sendcfg_ack_callback */
/* Renamed: param_1 -> cfg, param_2 -> ack_callback */

undefined4 protocol_sendcfg_ack_callback(int cfg,undefined4 ack_callback)

{
  *(undefined4 *)(cfg + 0x14) = ack_callback;
  return 0;
}



/* ===== UNIT END 0043b8e4_protocol_sendcfg_ack_callback ===== */
/* ===== UNIT BEGIN 0043b8f0_protocol_sendcfg_robot BYTES=297 SHA256=313894d53c311e66e92a82ee18d9f7a6f2b0be67a44f73446e2ac5be91950e6c ===== */
/* 0043b8f0 protocol_sendcfg_robot */
/* Renamed: param_1 -> cfg, param_2 -> robot_type, param_3 -> robot_id */

undefined4 protocol_sendcfg_robot(int cfg,undefined1 robot_type,undefined1 robot_id)

{
  *(undefined1 *)(cfg + 4) = robot_type;
  *(undefined1 *)(cfg + 5) = robot_id;
  return 0;
}



/* ===== UNIT END 0043b8f0_protocol_sendcfg_robot ===== */
/* ===== UNIT BEGIN 0043b900_protocol_sendcfg_attr BYTES=413 SHA256=1ca6143ddcc58d566ec2c6f9286ace45ff9317c474b38f474a8f45cee9ac7234 ===== */
/* 0043b900 protocol_sendcfg_attr */
/* Renamed: param_1 -> cfg, param_2 -> attr, param_3 -> period_ms, param_4 -> band, param_5 -> flag */

undefined4
protocol_sendcfg_attr(int cfg,undefined1 attr,undefined2 period_ms,byte band,byte flag)

{
  *(byte *)(cfg + 9) = *(byte *)(cfg + 9) & 0x18 | (band & 3) << 5 | flag & 7;
  *(undefined1 *)(cfg + 8) = attr;
  *(undefined2 *)(cfg + 6) = period_ms;
  return 0;
}



/* ===== UNIT END 0043b900_protocol_sendcfg_attr ===== */
/* ===== UNIT BEGIN 0043b934_protocol_sendcfg_version BYTES=244 SHA256=b3a7745c32b219b47bbbbb429f315bbeb52ab0bac2d515c9248dbb6073da3c32 ===== */
/* 0043b934 protocol_sendcfg_version */
/* Renamed: param_1 -> cfg, param_2 -> version */

undefined4 protocol_sendcfg_version(undefined2 *cfg,short version)

{
  if (version == 1) {
    *cfg = 1;
  }
  else {
    *cfg = 0;
  }
  return 0;
}



/* ===== UNIT END 0043b934_protocol_sendcfg_version ===== */
/* ===== UNIT BEGIN 0043b958_protocol_send BYTES=6236 SHA256=fba696a0bce2d577b7818c84f926e0418109f056ff353648521fbe4e208aa843 ===== */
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



/* ===== UNIT END 0043b958_protocol_send ===== */
/* ===== UNIT BEGIN 0043be2c_protocol_send_v0 BYTES=209 SHA256=3e477dd5cc0e7c49732e4e81a478e32f493aae5d8f3b80f9f95627b310ec9f40 ===== */
/* 0043be2c protocol_send_v0 */
/* Renamed: param_1 -> cfg, param_2 -> cmd_id */

void protocol_send_v0(undefined2 *cfg,undefined2 cmd_id)

{
  *cfg = 0;
  protocol_send(cfg,cmd_id);
  *cfg = 1;
  return;
}



/* ===== UNIT END 0043be2c_protocol_send_v0 ===== */
/* ===== UNIT BEGIN 0043be60_protocol_pack_forward BYTES=2119 SHA256=d42b3d4b566da553d5d1949d45738bc81c1e28177a62db18edafc725b3de097b ===== */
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



/* ===== UNIT END 0043be60_protocol_pack_forward ===== */
/* ===== UNIT BEGIN 0043c008_protocol_pack_ack_send BYTES=609 SHA256=d77496535554cf1cd43cce710a72e030eee12eaa73fa88f67610e1baa2993069 ===== */
/* 0043c008 protocol_pack_ack_send */
/* Renamed: param_1 -> pack, auStack_20 -> sendcfg, local_17 -> ack_byte */

undefined4 protocol_pack_ack_send(int pack)

{
  undefined1 sendcfg [9];
  unsigned char __pad16[16]; unsigned char __frame[144];
#define ack_byte (*( undefined1 * )( __frame + 0 )) /* was local_17 */
  protocol_sendcfg_receiver
            (sendcfg,*(undefined1 *)(pack + 8),*(byte *)(pack + 9) >> 5,
             *(byte *)(pack + 9) & 0x1f);
  ack_byte = 0x80;
  protocol_send(sendcfg,*(ushort *)(pack + 0xd) >> 8 | *(ushort *)(pack + 0xd) << 8,
                pack + 10,2);
  return 0;
}



/* ===== UNIT END 0043c008_protocol_pack_ack_send ===== */
/* ===== UNIT BEGIN 0043c07c_protocol_remove_resend_node BYTES=1343 SHA256=df3937dcfa3c10f27b1ba0f83e35917151fddd999dd2da61a7dac72306c1c3b3 ===== */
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



/* ===== UNIT END 0043c07c_protocol_remove_resend_node ===== */
/* ===== UNIT BEGIN 0043c15c_protocol_flush_list BYTES=4640 SHA256=32e1a5dad8823f603bbb7bce7d006c84c07cc189ef8bac9c44ae4bb4d9ce1dd1 ===== */
extern void dbgv(const char*,unsigned);
/* 0043c15c protocol_flush_list */
/* Renamed: param_1 -> port, cVar1 -> retry, uVar2 -> pkt_type, uVar3 -> pack_len, bVar4 -> free_node, piVar5 -> next_link, piVar8 -> node, piVar9 -> next_node ... */

#define CB_K(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)

undefined4 protocol_flush_list(int_u *port)

{
  char retry;
  undefined1 pkt_type;
  undefined2 pack_len;
  bool free_node;
  int_u *next_link;
  uint i;
  int work_i32;
  int_u *node;
  int_u *next_node;
  unsigned char __pad16[16]; unsigned char __frame[28];
#define route_info (*( undefined1 (*)[20] )( __frame + 0 )) /* was local_38 */
  if (*(char *)((int)port + 0x17) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(port + 7));
    node = (int_u *)port[3];
    next_node = (int_u *)((int_u *)port[3])[1];
    while (node != port + 2) {
      if (*(char *)(node + 4) == -1) {
        if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
          (*(code *)node[8])(node,1);
        }
        next_link = (int_u *)node[1];
        work_i32 = *node;
        *(int_u **)(work_i32 + 4) = next_link;
        *next_link = work_i32;
LAB_0043c270:
        protocol_port_free(node);
        *(char *)((int)port + 0x17) = *(char *)((int)port + 0x17) + -1;
      }
      else {
        work_i32 = protocol_port_get_time();
        if ((uint)*(ushort *)((int)node + 0x1a) < (uint)(work_i32 - node[7])) {
          if (*(char *)(node + 4) == '\0') {
            if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
              (*(code *)node[8])(node,0);
            }
            *(int_u *)node[1] = *node;
            *(int_u *)(*node + 4) = node[1];
            goto LAB_0043c270;
          }
          *(char *)(node + 4) = *(char *)(node + 4) + -1;
          *(char *)((int)node + 0x11) = *(char *)((int)node + 0x11) + '\x01';
          if (CB_K(node[9])) {
          dbgv("flush9",(unsigned)node);
          dbgv("flushcb9",(unsigned)node[9]);
            (*(code *)node[9])(node);
          }
          protocol_link_test_resend_flush_hook(node);
          work_i32 = node[2];
          pack_len = *(undefined2 *)(node + 3);
          pkt_type = *(undefined1 *)((int)node + 0x12);
          for (i = 0; i < 7; i = i + 1) {
            route_info[i] = *(undefined1 *)((int)node + i + 0x13);
          }
          protocol_port_transmit(port + 4,work_i32,pack_len,pkt_type);
          work_i32 = protocol_port_get_time();
          node[7] = work_i32;
        }
      }
      node = next_node;
      next_node = (int_u *)next_node[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(port + 7));
  }
  if (*(char *)((int)port + 0x16) != '\0') {
    pthread_mutex_lock((pthread_mutex_t *)(port + 7));
    node = (int_u *)port[1];
    next_node = (int_u *)((int_u *)port[1])[1];
    while (node != port) {
      retry = *(char *)(node + 4);
      if (retry != '\0') {
        *(char *)(node + 4) = retry + -1;
        if ((retry == '\x01') && (*(short_u *)((int)node + 0x1a) == 0)) {
          if (CB_K(node[8])) {
          dbgv("flush8",(unsigned)node);
          dbgv("flushcb8",(unsigned)node[8]);
            (*(code *)node[8])(node,1);
          }
          free_node = true;
          *(int_u *)node[1] = *node;
          *(int_u *)(*node + 4) = node[1];
        }
        else {
          free_node = false;
          *(int_u *)node[1] = *node;
          *(int_u *)(*node + 4) = node[1];
          work_i32 = port[2];
          *(int_u **)(work_i32 + 4) = node;
          *node = work_i32;
          node[1] = (int)(port + 2);
          port[2] = (int)node;
          *(char *)((int)port + 0x17) = *(char *)((int)port + 0x17) + '\x01';
          work_i32 = protocol_port_get_time();
          node[7] = work_i32;
        }
        if (CB_K(node[9])) {
          dbgv("flush9",(unsigned)node);
          dbgv("flushcb9",(unsigned)node[9]);
          (*(code *)node[9])(node);
        }
        *(char *)((int)port + 0x16) = *(char *)((int)port + 0x16) + -1;
        work_i32 = node[2];
        pack_len = *(undefined2 *)(node + 3);
        pkt_type = *(undefined1 *)((int)node + 0x12);
        for (i = 0; i < 7; i = i + 1) {
          route_info[i] = *(undefined1 *)((int)node + i + 0x13);
        }
        protocol_port_transmit(port + 4,work_i32,pack_len,pkt_type);
        if (free_node) {
          protocol_port_free(node);
        }
      }
      node = next_node;
      next_node = (int_u *)next_node[1];
    }
    pthread_mutex_unlock((pthread_mutex_t *)(port + 7));
  }
  return 0;
}



/* ===== UNIT END 0043c15c_protocol_flush_list ===== */
/* ===== UNIT BEGIN 0043ee10_protocol_broadcast BYTES=503 SHA256=51c5baeaacc93802197e85ea02447febf5119ba9afc2f93cd7a3b578f4acbb54 ===== */
#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 0043ee10 protocol_broadcast */
/* Renamed: param_1 -> enable, param_2 -> data, param_3 -> len, uVar1 -> rc */

undefined4 protocol_broadcast(char enable,undefined4 data,undefined4 len)

{
  undefined4 rc;
  
  rc = 0;
  if (enable != '\0') {
    if (p_periph_uart1_write_cb == (undefined *)0x0) {
      rc = 0xffffffff;
    }
    else {
      (*(code*)(uintptr_t)p_periph_uart1_write_cb)(data,len);
    }
  }
  return rc;
}



/* ===== UNIT END 0043ee10_protocol_broadcast ===== */
/* ===== UNIT BEGIN 0043ee68_protocol_user_init BYTES=2429 SHA256=55335dce6e4c91a30c25738701fbd7f08f10903d1a6a5560d4f082bd8613609a ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043ee68 protocol_user_init */
/* Renamed: __s -> recv, uVar1 -> scratch, iVar2 -> head_link, uVar3 -> robot_id, puVar4 -> port, __src -> port_desc, piVar5 -> recv_head, __s_00 -> port_obj ... */
#define k_protocol_port_obj_size 0x68
#define k_protocol_recv_obj_size 0x5c

undefined4 protocol_user_init(void)

{
  int_u *recv;
  undefined4 scratch;
  int head_link;
  undefined4 robot_id;
  undefined4 *port;
  char *port_desc;
  int_u *recv_head;
  undefined4 *port_obj;
  int i;
  
  port_desc = k_periph_uart1_name;
  port = &g_protocol_user_port0_resend_list;
  recv_head = &g_protocol_user_recv_tab;
  do {
    port_obj = port + -2;
    memset(port_obj,0,k_protocol_port_obj_size);
    *(char *)(port + 4) = (char)*(undefined4 *)(port_desc + -0x12);
    port[2] = *(undefined4 *)(port_desc + -0xe);
    strcpy((char *)(port + 0xb),port_desc);
    pthread_mutex_init((pthread_mutex_t *)(port + 5),(pthread_mutexattr_t *)0x0);
    port[-2] = port_obj;
    port[-1] = port_obj;
    *port = port;
    port[1] = port;
    *recv_head = (int)recv_head;
    recv_head[1] = (int)recv_head;
    for (i = 0; i < (int)(uint)*(ushort *)(port_desc + -2); i = i + 1) {
      recv = (int_u *)heap_malloc(k_protocol_recv_obj_size);
      scratch = heap_malloc(*(undefined4 *)(port_desc + -6));
      memset(recv,0,k_protocol_recv_obj_size);
      *(char *)((int)recv + 0x41) = (char)*(undefined4 *)(port_desc + -0x12);
      strncpy((char *)((int)recv + 0x49),port_desc,0x10);
      fifo_s_init(recv + 2,scratch,*(undefined4 *)(port_desc + -6));
      head_link = *recv_head;
      *(int_u **)(head_link + 4) = recv;
      *recv = head_link;
      recv[1] = (int)recv_head;
      *recv_head = (int)recv;
    }
    port_desc = port_desc + 0x44;
    port = port + 0x1a;
    recv_head = recv_head + 2;
  } while (port_desc != (char *)((int)&usb_state + 2));
  if (!rm_quiet) dbgv("pu@router",(unsigned)p_protocol_pre_route_cb);
  protocol_router_init(&k_protocol_router_table,0x10,&g_protocol_user_port_tab);
  if (!rm_quiet) dbgv("pu@router+",(unsigned)p_protocol_pre_route_cb);
  scratch = sysparam_get_robottype();
  robot_id = sysparam_get_robotid();
  protocol_local_init(scratch,robot_id,1,0,0);
  if (!rm_quiet) dbgv("pu@enc",(unsigned)p_protocol_pre_route_cb);
  protocol_encrypt_init();
  if (!rm_quiet) dbgv("pu@enc+",(unsigned)p_protocol_pre_route_cb);
  return 0;
}



/* ===== UNIT END 0043ee68_protocol_user_init ===== */
/* ===== UNIT BEGIN 0043f008_protocol_user_flush_sendlist BYTES=392 SHA256=5b00c0bc80898501823f920f9a8fb1f1ab6dcdc339682d40df573d50a6e4ef31 ===== */
/* 0043f008 protocol_user_flush_sendlist */
/* Rewritten: byte-walk over eight 0x68 send objects; Ghidra scaled the
   index again through a pointer expression. */

undefined4 protocol_user_flush_sendlist(void)

{
  uint off;

  off = 0;
  do {
    protocol_flush_list((undefined4 *)((uchar_u *)&g_protocol_user_port_tab + off));
    off = off + 0x68;
  } while (off != 0x340);
  return 0;
}

/* ===== UNIT END 0043f008_protocol_user_flush_sendlist ===== */
/* ===== UNIT BEGIN 0043f05c_protocol_user_unpack BYTES=1025 SHA256=3741c242f4d6f2a8730de078642342a1a9e4dbe64eeb44b8ca4626857713cd27 ===== */
/* 0043f05c protocol_user_unpack */
/* Renamed: param_1 -> port, puVar1 -> node, puVar2 -> tab, puVar3 -> next_node */

undefined4 protocol_user_unpack(int port)

{
  extern int rm_quiet; extern void dbgv(const char*,unsigned); static int seen; int dbg_n=0;
  undefined4 *node;
  undefined4 *tab;
  undefined4 *next_node;
  
  if (port == 0) {
    tab = &g_protocol_user_recv_tab;
    do {
      node = (undefined4 *)*tab;
      next_node = *(undefined4 **)*tab;
      if(!rm_quiet && !seen){ dbgv("upk_head",(unsigned)(uintptr_t)tab); dbgv("upk_h0",(unsigned)(uintptr_t)*tab); dbgv("upk_h1",(unsigned)(uintptr_t)tab[1]); }
      if(!rm_quiet && !seen && node != tab && ++dbg_n<20) dbgv("upk_n",(unsigned)(uintptr_t)node);
      while (node != tab) {
        protocol_extract();
        node = next_node;
        next_node = (undefined4 *)*next_node;
      }
      tab = tab + 2;
    } while (tab != (undefined4 *)((unsigned char *)&g_protocol_user_recv_tab + 0x40));
  }
  else {
    protocol_extract();
  }
  return 0;
}



/* ===== UNIT END 0043f05c_protocol_user_unpack ===== */
/* ===== UNIT BEGIN 0043f0e4_protocol_user_rcv_data BYTES=1021 SHA256=725f71c8424a31461a116cb7c1cef64c4298d4918bbd621e3030c67e1aa192ce ===== */
/* 0043f0e4 protocol_user_rcv_data */
/* Renamed: param_1 -> p_fifo, param_2 -> len, param_3 -> route_key, param_4 -> route_tag, iVar1 -> cmp, local_res8 -> route_key_lo, local_resc -> route_key_hi, puVar2 -> recv */

int protocol_user_rcv_data(undefined4 p_fifo,int len,uint route_key,undefined4 route_tag)

{
  int cmp;
  undefined4 *recv;
  uint route_key_lo;
  undefined4 route_key_hi;
  
  recv = (undefined4 *)(&g_protocol_user_recv_tab)[(route_key >> 0x18) * 2];
  route_key_lo = route_key;
  route_key_hi = route_tag;
  while( true ) {
    if (recv == &g_protocol_user_recv_tab + (route_key >> 0x18) * 2) {
      return 0x17;
    }
    cmp = memcmp((void *)((int)recv + 0x41),&route_key_lo,7);
    if (cmp == 0) break;
    if ((*(int_u *)((int)recv + 0x42) == 0) && (*(short_u *)((int)recv + 0x46) == 0)) {
      memcpy((void *)((int)recv + 0x41),&route_key_lo,7);
      break;
    }
    recv = (undefined4 *)*recv;
  }
  cmp = protocol_fifo_puts_noprotect(p_fifo,len,recv);
  return (uint)(len != cmp) << 1;
}



/* ===== UNIT END 0043f0e4_protocol_user_rcv_data ===== */
/* ===== UNIT BEGIN 0043f1d0_tiny_protocol_handler BYTES=181 SHA256=55c2ff77c9b25f15d5bba5e4674029e7ae09b400e3ded1ef6a0715393407a9e9 ===== */
/* 0043f1d0 tiny_protocol_handler */
/* Renamed: param_1 -> pack */

void tiny_protocol_handler(int pack)

{
  if (pack == 0) {
    return;
  }
  com_svrsock_write();
  return;
}



/* ===== UNIT END 0043f1d0_tiny_protocol_handler ===== */
/* ===== UNIT BEGIN 0043f1e8_tiny_protocol_unpack BYTES=917 SHA256=e1e329485bca564119dacc612ff60007dd5eaff96312b2eda57a46ca9f810762 ===== */
/* 0043f1e8 tiny_protocol_unpack */
/* Renamed: param_1 -> route_key, param_2 -> route_tag, iVar1 -> cmp, local_res0 -> route_key_lo, local_res4 -> route_key_hi, puVar2 -> recv */

undefined4 tiny_protocol_unpack(uint route_key,undefined4 route_tag)

{
  int cmp;
  undefined4 *recv;
  uint route_key_lo;
  undefined4 route_key_hi;
  
  recv = (undefined4 *)(&g_protocol_user_recv_tab)[(route_key >> 0x18) * 2];
  route_key_lo = route_key;
  route_key_hi = route_tag;
  while( true ) {
    if (recv == &g_protocol_user_recv_tab + (route_key >> 0x18) * 2) {
      return 0x17;
    }
    cmp = memcmp((void *)((int)recv + 0x41),&route_key_lo,7);
    if (cmp == 0) break;
    if ((*(int_u *)((int)recv + 0x42) == 0) && (*(short_u *)((int)recv + 0x46) == 0)) {
      memcpy((void *)((int)recv + 0x41),&route_key_lo,7);
      break;
    }
    recv = (undefined4 *)*recv;
  }
  tiny_protocol_extract(recv);
  return 0;
}



/* ===== UNIT END 0043f1e8_tiny_protocol_unpack ===== */
/* ===== UNIT BEGIN 0043f2b4_protocol_port_cmd_handler BYTES=207 SHA256=c6539c0e8ac6c860b95ef84e186bebb5b030c1bd0e77eb7ab59eb5ef491f56b8 ===== */
/* 0043f2b4 protocol_port_cmd_handler */
/* Renamed: param_1 -> pack */

undefined4 protocol_port_cmd_handler(undefined4 pack)

{
  protocol_print_pack_info(4,pack);
  pro_cmd_handler(pack);
  return 0;
}



/* ===== UNIT END 0043f2b4_protocol_port_cmd_handler ===== */
/* ===== UNIT BEGIN 0043f2f8_protocol_port_transmit BYTES=1500 SHA256=296542f1f5bccf1aa156f7c7d35e18acd29df476bd7e2c54c66f03107d8209d3 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 0043f2f8 protocol_port_transmit */
/* Renamed: param_1 -> transmit_cb, param_2 -> data, param_3 -> len, param_4 -> pkt_type, local_20 -> robot_id, local_1f -> module_attr, auStack_30 -> desc */

undefined4
protocol_port_transmit(undefined4 *transmit_cb,undefined4 data,undefined4 len,undefined1 pkt_type)

{
  undefined1 desc [16];
  unsigned char __pad16[16]; unsigned char __frame[144];
#define robot_id (*( char * )( __frame + 0 )) /* was local_20 */
#define module_attr (*( byte * )( __frame + 1 )) /* was local_1f */

  protocol_get_pack_robo_reciver(data,0,&robot_id);
  { extern void dbgv(const char*,unsigned); dbgv("tx_r",(unsigned char)robot_id); dbgv("tx_p2",(unsigned)(uintptr_t)data); }
  if (robot_id == -0x7f) {
    protocol_get_pack_desc(data,desc);
    com_svrsock_write_rmtool(data,len); dbgv("tx_rm",1);
  }
  if ((robot_id == -1) || ((module_attr & 0x1f) == 0x1f)) {
    protocol_broadcast(pkt_type,data,len);
  }
  else if ((robot_id == -0x80) && (g_protocol_server_port == '\x01')) {
    com_usb_write(data,len);
  }
  else if ((robot_id == (char)0x0f) && getenv("RM_WIFI")) { extern int com_svrsock_write(); com_svrsock_write(data,len); }
  else if (CBK(*transmit_cb)) {
    if (!rm_quiet) dbgv("tx_p1",(unsigned)transmit_cb); if (!rm_quiet) dbgv("tx_cb",(unsigned)*transmit_cb);
    (*(code *)*transmit_cb)(data,len);
  }
  return 0;
}



/* ===== UNIT END 0043f2f8_protocol_port_transmit ===== */
/* ===== UNIT BEGIN 0043f3f0_protocol_port_get_time BYTES=379 SHA256=ec4bd830f8d9e741dffbd57d53b4d78b6755d342f7a430a7f312d51fc8629db0 ===== */
/* 0043f3f0 protocol_port_get_time */
/* Renamed: local_10 -> tv */

/* WARNING: Removing unreachable block (ram,0x0043f430) */

int protocol_port_get_time(void)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define tv (*( timeval * )( __frame + 0 )) /* was local_10 */
  gettimeofday(&tv,(__timezone_ptr_t)0x0);
  return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}



/* ===== UNIT END 0043f3f0_protocol_port_get_time ===== */
/* ===== UNIT BEGIN 0043f440_protocol_port_rand_seed BYTES=100 SHA256=f082e046e980221e663728288ba4ba7c770999f24f4f0186ea1e2f3e92a7fca2 ===== */
/* 0043f440 protocol_port_rand_seed */

undefined4 protocol_port_rand_seed(void)

{
  return 0;
}



/* ===== UNIT END 0043f440_protocol_port_rand_seed ===== */
/* ===== UNIT BEGIN 0043f458_protocol_port_get_mem_ever_free BYTES=116 SHA256=4a37d048f5a385268ff6817b9e4e03213b672e9d745b82b87b50617da453907b ===== */
/* 0043f458 protocol_port_get_mem_ever_free */

undefined4 protocol_port_get_mem_ever_free(void)

{
  return 0;
}



/* ===== UNIT END 0043f458_protocol_port_get_mem_ever_free ===== */
/* ===== UNIT BEGIN 0043f460_protocol_add_send_node_callback BYTES=116 SHA256=5c69d04c59d9a7476122bb987076663a8c6408f222235918094417620e33c44d ===== */
/* 0043f460 protocol_add_send_node_callback */

undefined4 protocol_add_send_node_callback(void)

{
  return 0;
}



/* ===== UNIT END 0043f460_protocol_add_send_node_callback ===== */
/* ===== UNIT BEGIN 0043f46c_protocol_user_send_data BYTES=452 SHA256=45382340971e19093f2ffc1f7cc9b70cd3b0b2569654073ec175cd1464ee294b ===== */
/* 0043f46c protocol_user_send_data */
/* Renamed: param_1 -> route_key, param_2 -> cmd_id, param_3 -> data, param_4 -> data_len, auStack_28 -> sendcfg */

void protocol_user_send_data(uint route_key,undefined2 cmd_id,undefined4 data,undefined4 data_len)

{
  undefined1 sendcfg [24];
  
  protocol_sendcfg_receiver(sendcfg,route_key >> 0x18,route_key >> 0x15 & 7,route_key >> 0x10 & 0x1f);
  protocol_send(sendcfg,cmd_id,data,data_len);
  return;
}



/* ===== UNIT END 0043f46c_protocol_user_send_data ===== */
/* ===== UNIT BEGIN 0043f4e0_protocol_encrypt BYTES=772 SHA256=6ab2120c8d39b0ec17307be6b32ea19a0319edca2bcf35b04e1420379926c27c ===== */
/* 0043f4e0 protocol_encrypt */
/* Renamed: param_1 -> dst, param_2 -> src, param_3 -> len, param_4 -> crypt_mode, uVar1 -> rc, auStack_d0 -> crypt_ctx */

undefined4 protocol_encrypt(void *dst,void *src,size_t len,uint crypt_mode)

{
  undefined4 rc;
  undefined1 crypt_ctx [192];
  
  if (g_protocol_encrypt_enabled == '\0') {
    memcpy(dst,src,len);
    rc = 0x19;
  }
  else if ((crypt_mode & 7) == 2) {
    tea_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
    tea_cfb_encrypt(crypt_ctx,dst,src,len);
    rc = 0;
  }
  else {
    rc = 0xd;
    if ((crypt_mode & 7) == 1) {
      AES_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
      AES_CTR_xcrypt_buffer(crypt_ctx,dst,src,len);
      rc = 0;
    }
  }
  return rc;
}



/* ===== UNIT END 0043f4e0_protocol_encrypt ===== */
/* ===== UNIT BEGIN 0043f5b4_protocol_decrypt BYTES=772 SHA256=832f68a0004c90b57160f3cd026850d8c0cf0c44df84892e8ae55fb44b1049d9 ===== */
/* 0043f5b4 protocol_decrypt */
/* Renamed: param_1 -> dst, param_2 -> src, param_3 -> len, param_4 -> crypt_mode, uVar1 -> rc, auStack_d0 -> crypt_ctx */

undefined4 protocol_decrypt(void *dst,void *src,size_t len,uint crypt_mode)

{
  undefined4 rc;
  undefined1 crypt_ctx [192];
  
  if (g_protocol_encrypt_enabled == '\0') {
    memcpy(dst,src,len);
    rc = 0x19;
  }
  else if ((crypt_mode & 7) == 2) {
    tea_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
    tea_cfb_decrypt(crypt_ctx,dst,src,len);
    rc = 0;
  }
  else {
    rc = 0xd;
    if ((crypt_mode & 7) == 1) {
      AES_init_ctx_iv(crypt_ctx,&g_protocol_encrypt_key,&k_protocol_test_iv);
      AES_CTR_xcrypt_buffer(crypt_ctx,dst,src,len);
      rc = 0;
    }
  }
  return rc;
}



/* ===== UNIT END 0043f5b4_protocol_decrypt ===== */
/* ===== UNIT BEGIN 0043f688_protocol_get_kecek BYTES=184 SHA256=133d559dec48740989ea7fcd4b897f79a7cb873248d130b7e4a5a937faf9e3bc ===== */
/* 0043f688 protocol_get_kecek */
/* Renamed: param_1 -> kecek_out */

undefined4 protocol_get_kecek(void *kecek_out)

{
  memcpy(kecek_out,&g_protocol_kecek,0x10);
  return 0x10;
}



/* ===== UNIT END 0043f688_protocol_get_kecek ===== */
/* ===== UNIT BEGIN 0043f6b0_protocol_set_kecek BYTES=1271 SHA256=2ee1786d08c24cc511f711ee2c9fbdf2a766bc1d1dd984806c51e0923ba0f683 ===== */
/* 0043f6b0 protocol_set_kecek */
/* Renamed: param_1 -> kecek, param_2 -> kecek_len, uVar1 -> rc, local_28 -> tea_ctx_w0, local_24 -> tea_ctx_w1, local_20 -> tea_ctx_w2, local_1c -> tea_ctx_w3, local_18 -> tea_ctx_w4 ... */

undefined4 protocol_set_kecek(void *kecek,int kecek_len)

{
  undefined4 rc;
  unsigned char __pad16[16]; unsigned char __frame[36];
#define tea_ctx_w0 (*( undefined4 * )( __frame + 0 )) /* was local_28 */
#define tea_ctx_w1 (*( undefined4 * )( __frame + 4 )) /* was local_24 */
#define tea_ctx_w2 (*( undefined4 * )( __frame + 8 )) /* was local_20 */
#define tea_ctx_w3 (*( undefined4 * )( __frame + 12 )) /* was local_1c */
#define tea_ctx_w4 (*( undefined4 * )( __frame + 16 )) /* was local_18 */
#define tea_ctx_w5 (*( undefined4 * )( __frame + 20 )) /* was local_14 */

  tea_ctx_w0 = 0;
  tea_ctx_w1 = 0;
  tea_ctx_w2 = 0;
  tea_ctx_w3 = 0;
  tea_ctx_w4 = 0;
  tea_ctx_w5 = 0;
  rc = 0x1a;
  if ((g_protocol_encrypt_enabled != '\x01') && (rc = 0x18, kecek_len == 0x10)) {
    memcpy(&g_protocol_kecek,kecek,0x10);
    tea_init_ctx_iv(&tea_ctx_w0,&k_aes_test_key,&k_protocol_test_iv);
    tea_cfb_decrypt(&tea_ctx_w0,&g_protocol_encrypt_key,&g_protocol_kecek,0x10);
    g_protocol_encrypt_enabled = '\x01';
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 0043f6b0_protocol_set_kecek ===== */
/* ===== UNIT BEGIN 0043f768_protocol_encrypt_init BYTES=186 SHA256=4569cc1a50309f61e3ffe01d808341206df7b9663db40bd3827a2050fd10907a ===== */
/* 0043f768 protocol_encrypt_init */

undefined4 protocol_encrypt_init(void)

{
  g_protocol_encrypt_enabled = 1;
  memcpy(&g_protocol_encrypt_key,&k_aes_test_key,0x10);
  return 0;
}



/* ===== UNIT END 0043f768_protocol_encrypt_init ===== */
/* ===== UNIT BEGIN 0043f7b0_protocol_port_get_send_object_from_static BYTES=1211 SHA256=d0b1820d744944ea2f12523f53d3108cd0dd3179397854dc5c1540b3c5b92687 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f7b0 protocol_port_get_send_object_from_static */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, uVar1 -> rc, uVar2 -> idx */
#define k_protocol_route_entry_size 0x18
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object_from_static(uint route_key,int_u *send_obj_out,void *route_info_out)

{
  undefined4 rc;
  uint idx;
  
  idx = (uint)(byte)(&g_protocol_route_index_map)[route_key >> 0x18];
  if (!rm_quiet) dbgv("stat_key",route_key >> 0x18); if (!rm_quiet) dbgv("stat_idx",idx);
  rc = 0x20;
  if (idx != 0xff) {
    if (send_obj_out != (int_u *)0x0) {
      if (!rm_quiet) dbgv("stat_ob",*(byte *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10));
      *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10) * k_protocol_send_obj_size;
      if (!rm_quiet) dbgv("stat_res",(unsigned)*send_obj_out);
    }
    if (route_info_out != (void *)0x0) {
      memcpy(route_info_out,(void *)(p_protocol_route_tab + idx * k_protocol_route_entry_size + 10),7);
    }
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 0043f7b0_protocol_port_get_send_object_from_static ===== */
/* ===== UNIT BEGIN 0043f858_protocol_port_get_send_object_from_dynamic BYTES=1745 SHA256=2fea6c0c8750658d5f86c8d2b0503466a108359b8bbca18d654d459f2da2d359 ===== */
/* 0043f858 protocol_port_get_send_object_from_dynamic */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, iVar1 -> now_ms, piVar2 -> next_link, piVar3 -> entry, piVar4 -> next_entry, local_res0 -> key16 */
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object_from_dynamic(undefined4 route_key,int_u *send_obj_out,void *route_info_out)

{
  int now_ms;
  int_u *next_link;
  int_u *entry;
  int_u *next_entry;
  ushort key16;
  
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  entry = dynamic_route_table;
  next_entry = (int_u *)*dynamic_route_table;
  do {
    if ((int_u **)entry == &dynamic_route_table) {
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0x20;
    }
    now_ms = protocol_port_get_time();
    if ((uint)(now_ms - entry[5]) < 0x7d1) {
      key16._0_1_ = (char)((uint)route_key >> 0x18);
      if ((*(char *)(entry + 2) == key16._0_1_) &&
         (key16 = (ushort)((uint)route_key >> 0x10),
         (*(ushort *)(entry + 2) & 0x1f) == (key16 & 0x1f))) {
        if (send_obj_out != (int_u *)0x0) {
          *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)((int)entry + 10) * k_protocol_send_obj_size;
        }
        if (route_info_out != (void *)0x0) {
          memcpy(route_info_out,(void *)((int)entry + 10),7);
        }
        pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
        return 0;
      }
    }
    else {
      next_link = (int_u *)entry[1];
      now_ms = *entry;
      *(int_u **)(now_ms + 4) = next_link;
      *next_link = now_ms;
      protocol_port_free(entry);
    }
    entry = next_entry;
    next_entry = (int_u *)*next_entry;
  } while( true );
}



/* ===== UNIT END 0043f858_protocol_port_get_send_object_from_dynamic ===== */
/* ===== UNIT BEGIN 0043f9a0_protocol_port_get_send_object BYTES=1249 SHA256=9d1681a69fb3bb43a3246ad26ebe193919c89e90715489619ab89f1e6039abf8 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043f9a0 protocol_port_get_send_object */
/* Renamed: param_1 -> route_key, param_2 -> send_obj_out, param_3 -> route_info_out, param_4 -> allow_dynamic, iVar1 -> rc */
#define k_protocol_route_entry_size 0x18
#define k_protocol_send_obj_size 0x68

undefined4 protocol_port_get_send_object(undefined4 route_key,int_u *send_obj_out,void *route_info_out,char allow_dynamic)

{
  int rc;
  
  if (((allow_dynamic == '\0') || (rc = protocol_port_get_send_object_from_dynamic(), rc != 0)) &&
     (rc = protocol_port_get_send_object_from_static(route_key,send_obj_out,route_info_out), rc != 0)) {
    if (send_obj_out != (int_u *)0x0) {
      if (!rm_quiet) dbgv("gso_idx",g_protocol_route_cnt); if (!rm_quiet) dbgv("gso_obj",*(byte *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe));
      *send_obj_out = p_protocol_send_obj_tab + (uint)*(byte *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe) * k_protocol_send_obj_size;
    }
    if (route_info_out != (void *)0x0) {
      memcpy(route_info_out,(void *)(p_protocol_route_tab + g_protocol_route_cnt * k_protocol_route_entry_size + -0xe),7);
    }
  }
  return 0;
}



/* ===== UNIT END 0043f9a0_protocol_port_get_send_object ===== */
/* ===== UNIT BEGIN 0043fa8c_protocol_port_get_send_object_with_callback BYTES=1517 SHA256=5e096079fd6ae0b714cc1e835375ee7358f7cdf67aed773f6edaf7286eb87ac3 ===== */
extern void dbgv(const char*,unsigned);
/* 0043fa8c protocol_port_get_send_object_with_callback */
/* Renamed: param_1 -> route_key, param_2 -> route_key_hi, param_3 -> cmd_id, param_4 -> send_obj_out, param_5 -> route_info_out, local_res0 -> key_lo, local_res4 -> key_hi, uStack_26 -> cmd_id_be ... */

undefined4
protocol_port_get_send_object_with_callback
          (uint route_key,undefined4 route_key_hi,undefined2 cmd_id,undefined4 send_obj_out,undefined4 route_info_out)

{
  uint key_lo;
  undefined4 key_hi;
  undefined2 cmd_id_be;
  undefined1 *pre_cb_stack_arg;
  unsigned char __pad16[16]; unsigned char __frame[24];
#define pre_route_arg (*( undefined4 * )( __frame + 0 )) /* was local_20 */
#define route_flags (*( undefined1 (*)[8] )( __frame + 8 )) /* was local_18 */

  route_flags[0] = 1;
  key_lo = route_key;
  key_hi = route_key_hi;
  if (p_protocol_pre_route_cb != (code *)0x0) {
    dbgv("pre_cb",(unsigned)p_protocol_pre_route_cb); dbgv("pre_res0",key_lo);
    pre_route_arg = CONCAT22(cmd_id,pre_route_arg._2_2_);
    (*p_protocol_pre_route_cb)(cmd_id_be,&key_lo,pre_route_arg,route_flags);
    pre_cb_stack_arg = (undefined1 *)register0x00000074;
  }
  protocol_port_get_send_object(key_lo,send_obj_out,route_info_out,route_flags[0]);
  if (p_protocol_post_route_cb != (code *)0x0) {
    dbgv("post_cb",(unsigned)p_protocol_post_route_cb); dbgv("post_res0",key_lo);
    (*p_protocol_post_route_cb)(key_lo >> 0x10,CONCAT22(cmd_id,(short)pre_cb_stack_arg),route_info_out);
  }
  return 0;
}



/* ===== UNIT END 0043fa8c_protocol_port_get_send_object_with_callback ===== */
/* ===== UNIT BEGIN 0043fb58_protocol_user_update_dynamic_router BYTES=2994 SHA256=0dfdeb33a3bb82fbeb6e426e09dcf858e8e557126afadc687fb014464694d802 ===== */
/* 0043fb58 protocol_user_update_dynamic_router */
/* Renamed: param_1 -> route_key, param_2 -> target_key, param_3 -> route_info, param_4 -> cmd_id, bVar1 -> attr_bits, uVar2 -> now_ms, puVar3 -> entry, uVar4 -> module_id ... */

undefined4
protocol_user_update_dynamic_router(uint route_key,uint target_key,undefined4 route_info,undefined2 cmd_id)

{
  byte attr_bits;
  undefined4 now_ms;
  undefined4 *entry;
  uint module_id;
  undefined4 key_lo;
  uint target_key_lo;
  undefined4 route_info_lo;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define route_key_be (*( undefined4 * )( __frame + 0 )) /* was local_38 */
#define target_key_be (*( uint * )( __frame + 4 )) /* was local_34 */
#define route_info_be (*( undefined4 * )( __frame + 8 )) /* was local_30 */
#define flags_buf (*( char (*)[12] )( __frame + 16 )) /* was local_28 */

  char *flags_ptr;

  module_id = route_key >> 0x10 & 0x1f;
  target_key_lo = target_key;
  route_info_lo = route_info;
  if (p_protocol_update_route_cb != (code *)0x0) {
    flags_buf[0] = '\x01';
    route_info_lo._0_2_ = (undefined2)((uint)route_info >> 0x10);
    route_info_lo._2_1_ = (undefined1)((uint)route_info >> 8);
    flags_ptr = flags_buf;
    route_info_be = CONCAT22(route_info_lo._0_2_,CONCAT11(route_info_lo._2_1_,(undefined1)route_info_be));
    key_lo._0_2_ = (undefined2)(route_key >> 0x10);
    route_key_be = CONCAT22(key_lo._0_2_,cmd_id);
    target_key_be = target_key;
    (*p_protocol_update_route_cb)(route_key_be,target_key,route_info_be);
    if (flags_buf[0] == '\0') {
      return 0;
    }
  }
  pthread_mutex_lock((pthread_mutex_t *)protocol_router_mutex);
  entry = dynamic_route_table;
  do {
    if ((undefined4 **)entry == &dynamic_route_table) {
      key_lo._1_1_ = (byte)(route_key >> 0x10);
      attr_bits = key_lo._1_1_ & 0xe0;
      key_lo = CONCAT13((char)(route_key >> 0x18),CONCAT12(attr_bits | (byte)module_id,(short)route_key));
      protocol_port_get_send_object_from_static(key_lo,0,&route_key_be);
      if (route_key_be >> 0x18 != target_key >> 0x18) {
        entry = (undefined4 *)protocol_port_zalloc(0x18);
        *(undefined2 *)(entry + 2) = key_lo._0_2_;
        target_key_lo = CONCAT13((char)(target_key >> 0x18),target_key_lo._1_3_);
        memcpy((void *)((int)entry + 10),&target_key_lo,7);
        now_ms = protocol_port_get_time();
        entry[5] = now_ms;
        dynamic_route_table[1] = entry;
        *entry = dynamic_route_table;
        entry[1] = &dynamic_route_table;
        dynamic_route_table = entry;
      }
LAB_0043fce0:
      pthread_mutex_unlock((pthread_mutex_t *)protocol_router_mutex);
      return 0;
    }
    if ((((uint)*(byte *)((int)entry + 10) == target_key >> 0x18) &&
        ((*(ushort *)(entry + 2) & 0x1f) == module_id)) &&
       ((uint)*(byte *)(entry + 2) == route_key >> 0x18)) {
      now_ms = protocol_port_get_time();
      entry[5] = now_ms;
      goto LAB_0043fce0;
    }
    entry = (undefined4 *)*entry;
  } while( true );
}



/* ===== UNIT END 0043fb58_protocol_user_update_dynamic_router ===== */
/* ===== UNIT BEGIN 0043fd10_protocol_router_init BYTES=1394 SHA256=8874c79b0ea30eca251fc640dabf3229871d33722451476471cd1d7f197e1bb4 ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 0043fd10 protocol_router_init */
/* Renamed: param_1 -> route_tab, param_2 -> route_cnt, param_3 -> send_obj_tab, iVar1 -> route_tab_base, uVar2 -> idx */
#define k_protocol_route_entry_size 0x18

void protocol_router_init(int route_tab,uint route_cnt,int send_obj_tab)

{
  int route_tab_base;
  uint idx;
  
  p_protocol_router_dynamic_table = &dynamic_route_table;
  dynamic_route_table = &dynamic_route_table;
  pthread_mutex_init((pthread_mutex_t *)protocol_router_mutex,(pthread_mutexattr_t *)0x0);
  if (route_tab != 0) {
    p_protocol_route_tab = route_tab;
  }
  if (send_obj_tab != 0) {
    p_protocol_send_obj_tab = send_obj_tab;
  }
  g_protocol_route_cnt = route_cnt;
  memset(&g_protocol_route_index_map,0xff,0xff);
  route_tab_base = p_protocol_route_tab;
  for (idx = 0; idx < route_cnt; idx = idx + 1 & 0xff) {
    if (!rm_quiet) dbgv("rt_idx",idx); if (!rm_quiet) dbgv("rt_mod",*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 8));
    if (!rm_quiet) dbgv("rt_obj",*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 10));
    (&g_protocol_route_index_map)[*(byte *)(route_tab_base + idx * k_protocol_route_entry_size + 8)] = (char)idx;
  }
  if (!rm_quiet) dbgv("objbase",(unsigned)p_protocol_send_obj_tab); if (!rm_quiet) dbgv("tblbase",(unsigned)p_protocol_route_tab);
  return;
}



/* ===== UNIT END 0043fd10_protocol_router_init ===== */
/* ===== UNIT BEGIN 0043fde8_protocol_reg_pre_route_callback BYTES=273 SHA256=61cf62df89490468c3b1cc1e8a2c68becb7b7ded0fd127b8600655b81f5f3a2e ===== */
extern void dbgv(const char*,unsigned);
/* 0043fde8 protocol_reg_pre_route_callback */
/* Renamed: param_1 -> callback */

void protocol_reg_pre_route_callback(undefined4 callback)

{
  dbgv("regpre",(unsigned)callback);
  p_protocol_pre_route_cb = callback;
  return;
}



/* ===== UNIT END 0043fde8_protocol_reg_pre_route_callback ===== */
/* ===== UNIT BEGIN 0043fdf4_protocol_reg_post_route_callback BYTES=277 SHA256=4439d02ce79abe8670cbf45948a3a827eca2c7c0fd703f12631f792700b92c75 ===== */
extern void dbgv(const char*,unsigned);
/* 0043fdf4 protocol_reg_post_route_callback */
/* Renamed: param_1 -> callback */

void protocol_reg_post_route_callback(undefined4 callback)

{
  dbgv("regpost",(unsigned)callback);
  p_protocol_post_route_cb = callback;
  return;
}



/* ===== UNIT END 0043fdf4_protocol_reg_post_route_callback ===== */
/* ===== UNIT BEGIN 0043fe00_protocol_reg_update_dynamic_route_callback BYTES=221 SHA256=05bfca2a64027af6cd6e28d480b8aaa4061fcb5928fd55852be746ee3cf9c618 ===== */
/* 0043fe00 protocol_reg_update_dynamic_route_callback */
/* Renamed: param_1 -> callback */

void protocol_reg_update_dynamic_route_callback(undefined4 callback)

{
  p_protocol_update_route_cb = callback;
  return;
}



/* ===== UNIT END 0043fe00_protocol_reg_update_dynamic_route_callback ===== */
/* ===== UNIT BEGIN 0043fe10_protocol_extract BYTES=7895 SHA256=fecf0c416e745c708d65123dbe7ae6b94a2214baaac65b8f61a1825e2b9748f1 ===== */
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



/* ===== UNIT END 0043fe10_protocol_extract ===== */
/* ===== UNIT BEGIN 00440450_protocol_fifo_puts BYTES=151 SHA256=b174167d8f3b315a91d81926c3730c48688df8e4e7e2cf77c6e568409c6a6fa6 ===== */
/* 00440450 protocol_fifo_puts */

void protocol_fifo_puts(undefined4 data,undefined4 len,int fifo)

{
  fifo_s_puts(fifo + 8,data,len);
  return;
}



/* ===== UNIT END 00440450_protocol_fifo_puts ===== */
/* ===== UNIT BEGIN 00440468_protocol_fifo_puts_noprotect BYTES=181 SHA256=24341a71aceebf6697e0851a63427333cc2e2b81146f8d63c6c75ec4b2a4f3c4 ===== */
/* 00440468 protocol_fifo_puts_noprotect */

void protocol_fifo_puts_noprotect(undefined4 data,undefined4 len,int fifo)

{
  fifo_s_puts_noprotect(fifo + 8,data,len);
  return;
}



/* ===== UNIT END 00440468_protocol_fifo_puts_noprotect ===== */
