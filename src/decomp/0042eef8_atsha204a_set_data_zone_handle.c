/* 0042eef8 atsha204a_set_data_zone_handle */

void atsha204a_set_data_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  undefined1 status_saved;
  void *p_zone_buf;
  int slot_offset;
  int slot_idx;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define result_resp (*( undefined1 (*)[12] )( __frame + 0 ))
  result_resp[0] = 0;
  oled_disable();
  if (*(char *)(req_payload + 0xf) == '\0') {
    p_zone_buf = memcpy(&g_atsha_data_zone0_buf,(void *)(req_payload + 0x10),0x100);
    slot_idx = 0;
    slot_offset = 0;
    status_saved = result_resp[0];
    do {
      result_resp[0] = status_saved;
      slot_offset = atsha204a_write_slot(slot_idx,(int)p_zone_buf + slot_offset);
      result_resp[0] = (undefined1)slot_offset;
      if (slot_offset != 0) break;
      slot_idx = slot_idx + 1;
      slot_offset = slot_idx * 0x20;
      status_saved = 0;
    } while (slot_idx != 8);
  }
  else if (*(char *)(req_payload + 0xf) == '\x01') {
    slot_idx = 8;
    memcpy(&g_atsha_data_zone1_buf,(void *)(req_payload + 0x10),0x100);
    slot_offset = 0x100;
    status_saved = result_resp[0];
    do {
      result_resp[0] = status_saved;
      slot_offset = atsha204a_write_slot(slot_idx,&g_atsha_data_zone0_buf + slot_offset);
      result_resp[0] = (undefined1)slot_offset;
      if (slot_offset != 0) break;
      slot_idx = slot_idx + 1;
      slot_offset = slot_idx * 0x20;
      status_saved = 0;
    } while (slot_idx != 0x10);
  }
  oled_enable();
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140b,result_resp,1);
  return;
}


