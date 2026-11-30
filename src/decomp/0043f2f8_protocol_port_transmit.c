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


