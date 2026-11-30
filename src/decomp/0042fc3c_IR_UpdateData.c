/* 0042fc3c IR_UpdateData */

void IR_UpdateData(void)

{
  int read_len;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define ir_event_data (*( char (*)[4] )( __frame + 0 ))
#define ir_event_value (*( undefined4 * )( __frame + 4 ))

  read_len = lib_ir_read(ir_event_data);
  if (0 < read_len) {
    if (ir_event_data[0] == '\x01') {
      g_ir_raw_data = ir_event_value;
      return;
    }
    if (ir_event_data[0] == '\x02') {
      return;
    }
  }
  g_ir_raw_data = 0;
  return;
}


