/* 0042ec0c atsha204a_get_config_zone_handle */

void atsha204a_get_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  int read_status;
  undefined1 config_read_buf [20];
  undefined1 config_payload_buf [68];
  undefined1 sendcfg_buf [28];
  
  oled_disable();
  read_status = atcab_read_config_zone(config_read_buf);
  oled_enable();
  printf("cmd %x: get_config zone. status:%d\r\n",0x1408,-(uint)(read_status != 0));
  if (-(uint)(read_status != 0) == 0) {
    protocol_sendcfg_receiver
              (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
               *(byte *)(req_payload + 9) & 0x1f);
    protocol_send_v0(sendcfg_buf,0x1408,config_payload_buf,0x20);
  }
  return;
}


