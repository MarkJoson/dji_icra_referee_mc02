/* 0042fc94 IR_GetCode */

void IR_GetCode(void)

{
  int crc_status;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define ir_word_be (*( uint * )( __frame + 0 ))
#define ir_code_out (*( uint (*)[2] )( __frame + 4 ))

  ir_word_be = g_ir_raw_data << 0x18 | g_ir_raw_data >> 0x18 | (g_ir_raw_data & 0xff0000) >> 8 |
             (g_ir_raw_data & 0xff00) << 8;
  ir_code_out[0] = 0;
  crc_status = verify_crc8(&ir_word_be,4);
  if (crc_status == 0) {
    ir_code_out[0] = 0;
  }
  else {
    ir_code_out[0] = g_ir_raw_data & 0xffffff;
    event_publish(&g_ir_event_publisher,ir_code_out,4);
  }
  g_ir_code = ir_code_out[0];
  return;
}


