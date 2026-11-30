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


