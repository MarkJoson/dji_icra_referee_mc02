/* 00430908 Power_SetThreshold */

void Power_SetThreshold(short threshold)

{
  undefined4 threshold_f;
  unsigned char __pad16[16]; unsigned char __frame[6164];
#define pkt_field0 (*( undefined4 * )( __frame + 0 ))
#define pkt_field4 (*( undefined4 * )( __frame + 4 ))
#define pkt_field8 (*( undefined4 * )( __frame + 8 ))
#define pkt_field12 (*( undefined4 * )( __frame + 12 ))
#define pkt_field16 (*( undefined4 * )( __frame + 16 ))
#define pkt_field20 (*( undefined4 * )( __frame + 20 ))

  undefined1 sendcfg_buf [28];
  
  powerCalc = threshold;
  threshold_f = __floatsisf();
  pkt_field0 = threshold_f;
  pkt_field4 = __floatsisf((int)g_power_mgr_calc_limit);
  pkt_field8 = 0;
  pkt_field12 = 0;
  pkt_field16 = 0;
  pkt_field20 = 0;
  pkt_field0 = HOST_ENDIAN_FLOAT(threshold_f);
  pkt_field4 = HOST_ENDIAN_FLOAT(pkt_field4);
  if (-1 < powerCalc) {
    protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
    protocol_sendcfg_attr(sendcfg_buf,2,500,1,2);
    protocol_sendcfg_version(sendcfg_buf,1);
    protocol_send(sendcfg_buf,0x1804,&pkt_field0,0x18);
  }
  return;
}


