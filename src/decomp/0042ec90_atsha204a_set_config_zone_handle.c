/* 0042ec90 atsha204a_set_config_zone_handle */

void atsha204a_set_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  int status;
  char write_result;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define lock_status_resp (*( char (*)[24] )( __frame + 0 ))
#define result_buf (*( char (*)[8] )( __frame + 24 ))

  result_buf[0] = '\x02';
  memcpy(&g_atsha_config_zone_data,(void *)(req_payload + 0xf),0x20);
  oled_disable();
  lock_status_resp[0] = '\0';
  status = atcab_is_locked(0,lock_status_resp);
  write_result = '\x02';
  if ((status == 0) && (write_result = '\x01', lock_status_resp[0] == '\0')) {
    status = atcab_write_config_zone(&g_atsha_config_zone_buf);
    write_result = (status != 0) << 1;
  }
  result_buf[0] = write_result;
  oled_enable();
  protocol_sendcfg_receiver
            (lock_status_resp,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(lock_status_resp,0x1409,result_buf,1);
  return;
}


