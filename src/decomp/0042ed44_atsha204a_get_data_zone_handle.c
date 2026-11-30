/* 0042ed44 atsha204a_get_data_zone_handle */

/* ATSHA204a data zone geometry: 16 slots of 32 bytes = 256-byte zone. */
#define k_atsha_data_slot_size 0x20
#define k_atsha_data_zone_size 0x100

void atsha204a_get_data_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  char zone_sel_tmp;
  undefined *p_zone_data;
  int slot_next;
  int next_slot;
  int slot_idx;
  unsigned char __pad16[16]; unsigned char __frame[5146];
#define zone_sel (*( char * )( __frame + 0 ))
  undefined1 zone_data_buf [259];
  undefined1 sendcfg_buf [32];
  
  /* Request byte 0xf selects the data zone: 0 => zone 0 (slots 0-7),
     1 => zone 1 (slots 8-15). */
  zone_sel_tmp = *(char *)(req_payload + 0xf);
  zone_sel = zone_sel_tmp;
  oled_disable();
  if (zone_sel_tmp == '\0') {
    slot_idx = 0;
    do {
      slot_next = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_idx * k_atsha_data_slot_size,0,&k_atsha_data_key_zone0);
      slot_idx = slot_next;
    } while (slot_next != 4);
    slot_next = 0x80;
    slot_idx = 4;
    do {
      next_slot = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_next,4,&k_atsha_data_key_zone1);
      slot_next = next_slot * k_atsha_data_slot_size;
      slot_idx = next_slot;
    } while (next_slot != 8);
  }
  else if (zone_sel_tmp == '\x01') {
    slot_idx = 8;
    do {
      slot_next = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_idx * k_atsha_data_slot_size,8,&k_atsha_data_key_zone2);
      slot_idx = slot_next;
    } while (slot_next != 0xc);
    slot_next = 0x180;
    slot_idx = 0xc;
    do {
      next_slot = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_next,0xc,&k_atsha_data_key_zone3);
      slot_next = next_slot * k_atsha_data_slot_size;
      slot_idx = next_slot;
    } while (next_slot != 0x10);
  }
  oled_enable();
  if (zone_sel == '\0') {
    p_zone_data = &g_atsha204a_data_zone0_buf;
  }
  else {
    if (zone_sel != '\x01') goto LAB_0042eea8;
    p_zone_data = &g_atsha204a_data_zone1_buf;
  }
  memcpy(zone_data_buf,p_zone_data,k_atsha_data_zone_size);
LAB_0042eea8:
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140a,&zone_sel,0x101);
  return;
}


