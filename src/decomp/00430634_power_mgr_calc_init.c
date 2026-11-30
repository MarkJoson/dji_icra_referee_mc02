/* 00430634 power_mgr_calc_init */

void power_mgr_calc_init(short_u *calc_cfg)

{
  int thr_idx;
  int next_idx;
  undefined4 float_bits;
  unsigned char __pad16[16]; unsigned char __frame[6164];
#define calc_buffer_f (*( undefined4 * )( __frame + 0 ))
#define calc_limit_f (*( undefined4 * )( __frame + 4 ))
#define calc_field8 (*( undefined4 * )( __frame + 8 ))
#define calc_field12 (*( undefined4 * )( __frame + 12 ))
#define calc_field16 (*( undefined4 * )( __frame + 16 ))
#define calc_field20 (*( undefined4 * )( __frame + 20 ))

  undefined1 sendcfg_buf [24];
  
  g_power_mgr_calc_buffer = __floatsisf((int)calc_cfg[1]);
  g_power_mgr_calc_limit = calc_cfg[1];
  powerCalc = *calc_cfg;
  thr_idx = 0;
  do {
    next_idx = thr_idx + 1;
    (&g_power_mgr_level_thr0)[thr_idx] = *(undefined1 *)((int)calc_cfg + thr_idx + 8);
    thr_idx = next_idx;
  } while (next_idx != 6);
  calc_field8 = 0;
  calc_field12 = 0;
  calc_field16 = 0;
  calc_field20 = 0;
  float_bits = __floatsisf((int)powerCalc);
  calc_buffer_f = HOST_ENDIAN_FLOAT(float_bits);
  float_bits = __floatsisf((int)g_power_mgr_calc_limit);
  calc_limit_f = HOST_ENDIAN_FLOAT(float_bits);
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1804,&calc_buffer_f,0x18);
  return;
}


