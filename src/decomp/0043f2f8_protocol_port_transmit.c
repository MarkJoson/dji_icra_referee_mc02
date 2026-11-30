extern void dbgv(const char*,unsigned); extern int rm_quiet;
#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 0043f2f8 protocol_port_transmit */

undefined4
protocol_port_transmit(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4)

{
  undefined1 auStack_30 [16];
  unsigned char __pad16[16]; unsigned char __frame[144];
#define local_20 (*( char * )( __frame + 0 ))
#define local_1f (*( byte * )( __frame + 1 ))

  protocol_get_pack_robo_reciver(param_2,0,&local_20);
  { extern void dbgv(const char*,unsigned); dbgv("tx_r",(unsigned char)local_20); dbgv("tx_p2",(unsigned)(uintptr_t)param_2); }
  if (local_20 == -0x7f) {
    protocol_get_pack_desc(param_2,auStack_30);
    com_svrsock_write_rmtool(param_2,param_3); dbgv("tx_rm",1);
  }
  if ((local_20 == -1) || ((local_1f & 0x1f) == 0x1f)) {
    protocol_broadcast(param_4,param_2,param_3);
  }
  else if ((local_20 == -0x80) && (DAT_01893234 == '\x01')) {
    com_usb_write(param_2,param_3);
  }
  else if ((local_20 == (char)0x0f) && getenv("RM_WIFI")) { extern int com_svrsock_write(); com_svrsock_write(param_2,param_3); }
  else if (CBK(*param_1)) {
    if (!rm_quiet) dbgv("tx_p1",(unsigned)param_1); if (!rm_quiet) dbgv("tx_cb",(unsigned)*param_1);
    (*(code *)*param_1)(param_2,param_3);
  }
  return 0;
}


