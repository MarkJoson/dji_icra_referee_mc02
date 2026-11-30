/* 0042bc2c ui_send_msg_0x1801 (was FUN_0042bc2c) */
void ui_send_msg_0x1801(int msg_id,void *payload,size_t payload_len) __asm__("FUN_0042bc2c");
void ui_send_msg_0x1801(int msg_id,void *payload,size_t payload_len)

{
  /* wave 2: msg_id is sent byte-swapped as the 16-bit prefix before the payload. */
  /* wave 2: stack buffers and split packet fields renamed. */
  unsigned char __pad16[16]; unsigned char __frame[6161];
#define msg_id_be (*( ushort * )( __frame + 0 ))
  undefined1 send_buf [130];
  undefined1 sendcfg_ctx [28];
  
  msg_id_be = (ushort)((uint)msg_id >> 8) | (ushort)(msg_id << 8);
  memcpy(send_buf,payload,payload_len);
  protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x1801,&msg_id_be,payload_len + 2);
  return;
}


