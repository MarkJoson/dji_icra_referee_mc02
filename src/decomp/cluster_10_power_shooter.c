/* Cluster: power_shooter
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00412da8_FUN_00412da8 BYTES=415 SHA256=c366cf410350fc670f5ba2a0a94c926d1f734e93de75272fa933fde1ed0398bb ===== */
/* 00412da8 ntp_server_set_handle (was FUN_00412da8) */
/* event_id: unused; payload: 0x37 NTP server address */

void ntp_server_set_handle(undefined4 event_id,int payload) __asm__("FUN_00412da8");
void ntp_server_set_handle(undefined4 event_id,int payload)

{
  ntp_set_server_main(*(undefined4 *)(payload + 0xf));
  sysparam_set_ntp_ip(*(undefined4 *)(payload + 0xf));
  g_game_ntp_configured = 1;
  return;
}



/* ===== UNIT END 00412da8_FUN_00412da8 ===== */
/* ===== UNIT BEGIN 00412e00_FUN_00412e00 BYTES=222 SHA256=f7cf9f822dbc982d7ab76d102147ef6377e807f64d5b29772b3995ae4b1dc5c0 ===== */
/* 00412e00 power_mgr_shooter_off_timeout_cb (was FUN_00412e00) */
void power_mgr_shooter_off_timeout_cb(void) __asm__("FUN_00412e00");
void power_mgr_shooter_off_timeout_cb(void)

{
  power_mgr_config(2,2);
  return;
}



/* ===== UNIT END 00412e00_FUN_00412e00 ===== */
/* ===== UNIT BEGIN 00412e0c_FUN_00412e0c BYTES=219 SHA256=b8833623a8b44382cc3457cd879f7bcfdaba4211d51b9ba8e98e3b72c58aa20e ===== */
/* 00412e0c power_mgr_gimbal_off_timeout_cb (was FUN_00412e0c) */
void power_mgr_gimbal_off_timeout_cb(void) __asm__("FUN_00412e0c");
void power_mgr_gimbal_off_timeout_cb(void)

{
  power_mgr_config(1,2);
  return;
}



/* ===== UNIT END 00412e0c_FUN_00412e0c ===== */
/* ===== UNIT BEGIN 00412e18_FUN_00412e18 BYTES=222 SHA256=84bdfb74aec44d40c9a295e643d69f2ba78187706aebcb87a9c76a884c39552e ===== */
/* 00412e18 power_mgr_chassis_off_timeout_cb (was FUN_00412e18) */
void power_mgr_chassis_off_timeout_cb(void) __asm__("FUN_00412e18");
void power_mgr_chassis_off_timeout_cb(void)

{
  power_mgr_config(0,2);
  return;
}



/* ===== UNIT END 00412e18_FUN_00412e18 ===== */
/* ===== UNIT BEGIN 0042fd50_FUN_0042fd50 BYTES=855 SHA256=3282a740bf58125d7c1fe28965de8a554b8c12a5b98acbc6df524f557f55c7e7 ===== */
/* 0042fd50 ntp_build_ps_cmd (was FUN_0042fd50) */
void ntp_build_ps_cmd(char *cmd_buf,uint server_main,uint server_backup) __asm__("FUN_0042fd50");
void ntp_build_ps_cmd(char *cmd_buf,uint server_main,uint server_backup)

{
  uint ip_octet2;
  uint ip_octet3;
  
  ip_octet3 = server_main >> 0x10 & 0xff;
  ip_octet2 = server_main >> 8 & 0xff;
  if (server_main == server_backup) {
    snprintf(cmd_buf,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d\" | grep -v \"grep\"",server_main >> 0x18,
             ip_octet3,ip_octet2,server_main & 0xff);
  }
  else {
    snprintf(cmd_buf,0x100,"ps | grep \"ntpd -p %d.%d.%d.%d -p %d.%d.%d.%d\" | grep -v \"grep\"",
             server_main >> 0x18,ip_octet3,ip_octet2,server_main & 0xff,server_backup >> 0x18,server_backup >> 0x10 & 0xff,
             server_backup >> 8 & 0xff,server_backup & 0xff);
  }
  return;
}



/* ===== UNIT END 0042fd50_FUN_0042fd50 ===== */
/* ===== UNIT BEGIN 0042fde0_FUN_0042fde0 BYTES=784 SHA256=f3a54400774bafe396f193d25aa02ed126d135010f16af098aa89faa2f134eba ===== */
/* 0042fde0 ntp_build_start_cmd (was FUN_0042fde0) */
void ntp_build_start_cmd(char *cmd_buf,uint server_main,uint server_backup) __asm__("FUN_0042fde0");
void ntp_build_start_cmd(char *cmd_buf,uint server_main,uint server_backup)

{
  uint ip_octet2;
  uint ip_octet3;
  
  ip_octet3 = server_main >> 0x10 & 0xff;
  ip_octet2 = server_main >> 8 & 0xff;
  if (server_main == server_backup) {
    snprintf(cmd_buf,0x100,"ntpd -p %d.%d.%d.%d",server_main >> 0x18,ip_octet3,ip_octet2,server_main & 0xff);
  }
  else {
    snprintf(cmd_buf,0x100,"ntpd -p %d.%d.%d.%d -p %d.%d.%d.%d",server_main >> 0x18,ip_octet3,ip_octet2,
             server_main & 0xff,server_backup >> 0x18,server_backup >> 0x10 & 0xff,server_backup >> 8 & 0xff,
             server_backup & 0xff);
  }
  return;
}



/* ===== UNIT END 0042fde0_FUN_0042fde0 ===== */
/* ===== UNIT BEGIN 0042fe70_FUN_0042fe70 BYTES=1205 SHA256=95176a6a65c1d4e36205b461c825d91b4cb74eb5af47dc12b272e1b87c83756e ===== */
/* 0042fe70 ntp_monitor_thread (was FUN_0042fe70) */
void ntp_monitor_thread(void) __asm__("FUN_0042fe70");
void ntp_monitor_thread(void)

{
  bool grace_active;
  int popen_result;
  uint grace_sec;
  undefined1 ps_cmd_buf [256];
  char start_cmd_buf [256];
  
  ntp_build_ps_cmd(ps_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
  grace_sec = 0;
  ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
  system(start_cmd_buf);
  grace_active = true;
  do {
    if (grace_active) {
      grace_sec = grace_sec + 1;
    }
    else {
      popen_result = get_popen_result(ps_cmd_buf,start_cmd_buf,0x100,0);
      grace_sec = 0;
      if (popen_result == 0) {
        system("killall ntpd");
        ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
        system(start_cmd_buf);
      }
    }
    if (g_ntp_server_changed != '\0') {
      system("killall ntpd");
      ntp_build_start_cmd(start_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
      system(start_cmd_buf);
      ntp_build_ps_cmd(ps_cmd_buf,g_ntp_server_main,g_ntp_server_backup);
      g_ntp_server_changed = '\0';
    }
    sleep(1);
    grace_active = grace_sec < 0xb;
  } while( true );
}



/* ===== UNIT END 0042fe70_FUN_0042fe70 ===== */
/* ===== UNIT BEGIN 0042ff6c_ntp_init BYTES=521 SHA256=6288cc218aa1c53962bdad2177d9ac1ea593776f48f4664ff9d76c9f33b1e622 ===== */
/* 0042ff6c ntp_init */

void ntp_init(in_addr_t server_main,in_addr_t server_backup)

{
  if (server_main == 0) {
    server_main = inet_addr("192.168.1.2");
  }
  g_ntp_server_main = server_main;
  if (server_backup == 0) {
    server_backup = inet_addr("192.168.1.1");
  }
  g_ntp_server_backup = server_backup;
  if (g_ntp_thread == 0) {
    dbgv("pcreate",(unsigned)(ntp_monitor_thread)), pthread_create((pthread_t *)&g_ntp_thread,(pthread_attr_t *)0x0,ntp_monitor_thread,(void *)0x0);
    return;
  }
  return;
}



/* ===== UNIT END 0042ff6c_ntp_init ===== */
/* ===== UNIT BEGIN 0042fff8_ntp_set_server_main BYTES=208 SHA256=8bfd766a50971f2cf130b720e5c68be7b86df8b1502bcbe27efa59698abedf56 ===== */
/* 0042fff8 ntp_set_server_main */

void ntp_set_server_main(int server_addr)

{
  if (server_addr != g_ntp_server_main) {
    g_ntp_server_changed = 1;
    g_ntp_server_main = server_addr;
  }
  return;
}



/* ===== UNIT END 0042fff8_ntp_set_server_main ===== */
/* ===== UNIT BEGIN 00430020_ntp_set_server_backup BYTES=216 SHA256=899f115e32b004161995dead3cfb6b7901c5862f61213c98006cd77b03e19ad2 ===== */
/* 00430020 ntp_set_server_backup */

void ntp_set_server_backup(int server_addr)

{
  if (server_addr != g_ntp_server_backup) {
    g_ntp_server_changed = 1;
    g_ntp_server_backup = server_addr;
  }
  return;
}



/* ===== UNIT END 00430020_ntp_set_server_backup ===== */
/* ===== UNIT BEGIN 00430048_ntp_timestamp_us BYTES=358 SHA256=4c99b86b78a7ccf4264230250bb003833570e575c0e8d9b6e252e949c53f1949 ===== */
/* 00430048 ntp_timestamp_us */

undefined4 ntp_timestamp_us(void)

{
  unsigned char __pad16[16]; unsigned char __frame[48];
#define now_timeval (*( timeval * )( __frame + 0 ))
  gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)now_timeval.tv_sec * 1000000 + (longlong)now_timeval.tv_usec) >> 0x20
              );
}



/* ===== UNIT END 00430048_ntp_timestamp_us ===== */
/* ===== UNIT BEGIN 00430098_ntp_timestamp_ms BYTES=425 SHA256=555e16633ef1f90a250cf7e773f6f1a0fe4daeb1d543c46442f1b4c32859d1b5 ===== */
/* 00430098 ntp_timestamp_ms */

/* WARNING: Removing unreachable block (ram,0x004300bc) */

undefined4 ntp_timestamp_ms(void)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
  gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
  return (int)((ulonglong)((longlong)now_timeval.tv_sec * 1000 + (longlong)(now_timeval.tv_usec / 1000))
              >> 0x20);
}



/* ===== UNIT END 00430098_ntp_timestamp_ms ===== */
/* ===== UNIT BEGIN 004300f8_ntp_timestamp_s BYTES=259 SHA256=758f8249d75be410248cd35b7ce875e1e2cf5036afbe66e7cc47e0de97ff797d ===== */
/* 004300f8 ntp_timestamp_s */

__time_t ntp_timestamp_s(void)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define now_timeval (*( timeval * )( __frame + 0 ))
  gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
  return now_timeval.tv_sec;
}



/* ===== UNIT END 004300f8_ntp_timestamp_s ===== */
/* ===== UNIT BEGIN 00430120_power_mgr_init BYTES=114 SHA256=fd034d6ad06e2791a25afda6f891f9a6401404e234746bc4c917c8a3dc2fba12 ===== */
/* 00430120 power_mgr_init */

void power_mgr_init(void)

{
  memset(&g_power_mgr_voltage0,0,0x30);
  return;
}



/* ===== UNIT END 00430120_power_mgr_init ===== */
/* ===== UNIT BEGIN 00430134_power_mgr_data_update BYTES=2142 SHA256=30e5ea13e433e552218576b30eb63be9f701ea0e0ad8007670979708169fec83 ===== */
/* 00430134 power_mgr_data_update */

void power_mgr_data_update(uint raw_payload)

{
  uint align_off;
  uint align_tail;
  undefined4 voltage0;
  undefined4 current0;
  undefined4 power0;
  undefined4 power_buffer0;
  undefined4 voltage1;
  undefined4 current1;
  undefined4 power1;
  undefined4 power_buffer1;
  undefined4 voltage2;
  undefined4 current2;
  undefined4 power2;
  
  /* Payload: one big-endian float per field; each channel has voltage,
     current, power and power buffer at consecutive offsets. */
  if (raw_payload != 0) {
    align_off = raw_payload & 3;
    align_tail = raw_payload + 3 & 3;
    voltage0 = HOST_ENDIAN_FLOAT((*(int_u *)(raw_payload - align_off) << align_off * 8 |
                              raw_payload & 0xffffffffU >> (4 - align_off) * 8) & -1 << (align_tail + 1) * 8 |
                              *(uint *)((raw_payload + 3) - align_tail) >> (3 - align_tail) * 8);
    current0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 4));
    power0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 8));
    power_buffer0 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0xc));
    voltage1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x10));
    current1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x14));
    power1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x18));
    power_buffer1 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x1c));
    voltage2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x20));
    current2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x24));
    power2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x28));
    g_power_mgr_power_buffer2 = HOST_ENDIAN_FLOAT(*(undefined4 *)(raw_payload + 0x2c));
    g_power_mgr_voltage0 = voltage0;
    g_power_mgr_current0 = current0;
    g_power_mgr_power0 = power0;
    g_power_mgr_power_buffer0 = power_buffer0;
    g_power_mgr_voltage1 = voltage1;
    g_power_mgr_current1 = current1;
    g_power_mgr_power1 = power1;
    g_power_mgr_power_buffer1 = power_buffer1;
    g_power_mgr_voltage2 = voltage2;
    g_power_mgr_current2 = current2;
    g_power_mgr_power2 = power2;
  }
  return;
}



/* ===== UNIT END 00430134_power_mgr_data_update ===== */
/* ===== UNIT BEGIN 00430360_power_mgr_config BYTES=406 SHA256=040c7a7a673dc73619740f34c8715756eac90bbdbf876c3030f5af5c5ebea956 ===== */
/* 00430360 power_mgr_config */

void power_mgr_config(int channel_id,undefined1 switch_state)

{
  mon_power_mgr_switch_current_update();
  if (channel_id == 1) {
    g_power_mgr_switch_target_ch1 = switch_state;
  }
  else if (channel_id == 0) {
    g_power_mgr_switch_target_ch0 = switch_state;
  }
  else if (channel_id == 2) {
    g_power_mgr_switch_target_ch2._0_1_ = switch_state;
  }
  return;
}



/* ===== UNIT END 00430360_power_mgr_config ===== */
/* ===== UNIT BEGIN 004303c4_power_mgr_loop BYTES=1223 SHA256=b07dc66436b568cbf706bb9b9d6ee02c36360696d94e49c914a21b3f0bc32276 ===== */
/* 004303c4 power_mgr_loop */

void power_mgr_loop(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define switch_cmd_ch0 (*( char * )( __frame + 0 ))
#define switch_cmd_ch1 (*( char * )( __frame + 1 ))
#define switch_cmd_ch2 (*( char * )( __frame + 2 ))

  switch_cmd_ch0 = '\0';
  switch_cmd_ch1 = '\0';
  switch_cmd_ch2 = '\0';
  if ((g_power_mgr_switch_current_ch0 == g_power_mgr_switch_target_ch0) || (g_power_mgr_switch_target_ch0 == '\0')) {
    if ((g_power_mgr_switch_current_ch1 == g_power_mgr_switch_target_ch1) || (g_power_mgr_switch_target_ch1 == '\0')) {
      if (g_power_mgr_switch_current_ch2 == g_power_mgr_switch_target_ch2._0_1_) {
        return;
      }
      if (g_power_mgr_switch_target_ch2._0_1_ == '\0') {
        return;
      }
      switch_cmd_ch2 = g_power_mgr_switch_target_ch2._0_1_;
    }
    else {
      switch_cmd_ch1 = g_power_mgr_switch_target_ch1;
    }
  }
  else {
    switch_cmd_ch0 = g_power_mgr_switch_target_ch0;
  }
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1802,&switch_cmd_ch0,3);
  return;
}



/* ===== UNIT END 004303c4_power_mgr_loop ===== */
/* ===== UNIT BEGIN 004304a4_power_mgr_get_switch_state_taget BYTES=330 SHA256=596937c8700fec4523675354c0d4d7ffb47a10b5ec2e310ea3df49f935720a90 ===== */
/* 004304a4 power_mgr_get_switch_state_taget */

void power_mgr_get_switch_state_taget(undefined1 *state_out)

{
  undefined1 target_ch2;
  
  *state_out = g_power_mgr_switch_target_ch0;
  target_ch2 = g_power_mgr_switch_target_ch2._0_1_;
  state_out[1] = g_power_mgr_switch_target_ch1;
  state_out[2] = target_ch2;
  return;
}



/* ===== UNIT END 004304a4_power_mgr_get_switch_state_taget ===== */
/* ===== UNIT BEGIN 004304cc_power_mgr_get_switch_state_current BYTES=334 SHA256=4bf6e987bcc016a4ef5a332488833dce1d79d70d94a7cedeada8ab4d9ee917b4 ===== */
/* 004304cc power_mgr_get_switch_state_current */

void power_mgr_get_switch_state_current(undefined1 *state_out)

{
  undefined1 current_ch2;
  
  *state_out = g_power_mgr_switch_current_ch0;
  current_ch2 = g_power_mgr_switch_current_ch2;
  state_out[1] = g_power_mgr_switch_current_ch1;
  state_out[2] = current_ch2;
  return;
}



/* ===== UNIT END 004304cc_power_mgr_get_switch_state_current ===== */
/* ===== UNIT BEGIN 004304f4_power_mgr_get_voltage BYTES=292 SHA256=37eb2d5f40fbd9f4336aa260715e3110f8ae269d0afe0fc8871c75088b4bac32 ===== */
/* 004304f4 power_mgr_get_voltage */

undefined4 power_mgr_get_voltage(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_voltage1;
  }
  if (channel_id == 0) {
    return g_power_mgr_voltage0;
  }
  if (channel_id == 2) {
    return g_power_mgr_voltage2;
  }
  return 0;
}



/* ===== UNIT END 004304f4_power_mgr_get_voltage ===== */
/* ===== UNIT BEGIN 00430544_power_mgr_get_current BYTES=292 SHA256=579684faa43a2008e06a593d96f77e78a1c1cdd2e0dbd45400174267aa809c99 ===== */
/* 00430544 power_mgr_get_current */

undefined4 power_mgr_get_current(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_current1;
  }
  if (channel_id == 0) {
    return g_power_mgr_current0;
  }
  if (channel_id == 2) {
    return g_power_mgr_current2;
  }
  return 0;
}



/* ===== UNIT END 00430544_power_mgr_get_current ===== */
/* ===== UNIT BEGIN 00430594_power_mgr_get_power BYTES=282 SHA256=7d4cd3dba41a62299bf47a5fed7b5a0f271a6f85eb8ca168b4b8a4348eb3c1d7 ===== */
/* 00430594 power_mgr_get_power */

undefined4 power_mgr_get_power(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_power1;
  }
  if (channel_id == 0) {
    return g_power_mgr_power0;
  }
  if (channel_id == 2) {
    return g_power_mgr_power2;
  }
  return 0;
}



/* ===== UNIT END 00430594_power_mgr_get_power ===== */
/* ===== UNIT BEGIN 004305e4_power_mgr_get_powerbuffer BYTES=315 SHA256=a8e46583c2e5409d68982a9f917e0101b4351265d73c8d2c2b36c399ee548523 ===== */
/* 004305e4 power_mgr_get_powerbuffer */

undefined4 power_mgr_get_powerbuffer(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_power_buffer1;
  }
  if (channel_id == 0) {
    return g_power_mgr_power_buffer0;
  }
  if (channel_id == 2) {
    return g_power_mgr_power_buffer2;
  }
  return 0;
}



/* ===== UNIT END 004305e4_power_mgr_get_powerbuffer ===== */
/* ===== UNIT BEGIN 00430634_power_mgr_calc_init BYTES=1372 SHA256=984d66e4cbee0ebdc8072a1c0c279a7e494c2f79292c4029df5431a009e677f1 ===== */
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



/* ===== UNIT END 00430634_power_mgr_calc_init ===== */
/* ===== UNIT BEGIN 00430764_power_mgr_calc_update BYTES=1725 SHA256=89a40928fbd4271abb582aecf7634c51623eb7b81f4810596fa5f3cacf1140a2 ===== */
/* 00430764 power_mgr_calc_update */

undefined4 power_mgr_calc_update(void)

{
  int cmp_result;
  undefined4 power_buffer_f;
  undefined4 limit_f;
  undefined1 level_coef;
  int power_limit_i;
  
  power_buffer_f = g_power_mgr_power_buffer0;
  power_limit_i = (int)powerCalc;
  if (power_limit_i < 1) {
    g_power_mgr_calc_buffer = __floatsisf((int)g_power_mgr_calc_limit);
    return 0;
  }
  g_power_mgr_calc_buffer = g_power_mgr_power_buffer0;
  cmp_result = __lesf2(g_power_mgr_power_buffer0,0);
  if (0 < cmp_result) {
    g_power_mgr_hurt_percent = 0;
    limit_f = __floatsisf((int)g_power_mgr_calc_limit);
    power_limit_i = __gtsf2(power_buffer_f,limit_f);
    if (power_limit_i < 1) {
      return 0;
    }
    g_power_mgr_calc_buffer = limit_f;
    return 0;
  }
  power_buffer_f = __floatsisf(power_limit_i);
  limit_f = __subsf3(g_power_mgr_power0,power_buffer_f);
  limit_f = __mulsf3(limit_f,k_common_percent_scale_100);
  power_buffer_f = __divsf3(limit_f,power_buffer_f);
  limit_f = __floatsisf(g_power_mgr_level_thr2);
  power_limit_i = __gtsf2(power_buffer_f,limit_f);
  if (power_limit_i < 1) {
    limit_f = __floatsisf(g_power_mgr_level_thr1);
    power_limit_i = __gtsf2(power_buffer_f,limit_f);
    if (power_limit_i < 1) {
      limit_f = __floatsisf(g_power_mgr_level_thr0);
      power_limit_i = __gtsf2(power_buffer_f,limit_f);
      if (power_limit_i < 1) {
        return 1;
      }
      level_coef = g_power_mgr_level_coef0;
    }
    else {
      level_coef = g_power_mgr_level_coef1;
    }
  }
  else {
    level_coef = g_power_mgr_level_coef2;
  }
  power_buffer_f = __floatsisf(level_coef);
  g_power_mgr_hurt_percent = __mulsf3(power_buffer_f,k_power_mgr_scale_0_1);
  return 1;
}



/* ===== UNIT END 00430764_power_mgr_calc_update ===== */
/* ===== UNIT BEGIN 004308e8_Power_GetPower BYTES=99 SHA256=e54f74c56385e4b42e3abb6f8f540476a19c3375f1df46f93eb294b52acdb686 ===== */
/* 004308e8 Power_GetPower */

undefined4 Power_GetPower(void)

{
  return g_power_mgr_power0;
}



/* ===== UNIT END 004308e8_Power_GetPower ===== */
/* ===== UNIT BEGIN 004308f8_Power_GetThreshold BYTES=96 SHA256=f85563caf1cafa49363980c373a98ff2d53eb598bb072392b68dbf03b0698f01 ===== */
/* 004308f8 Power_GetThreshold */

int Power_GetThreshold(void)

{
  return (int)powerCalc;
}



/* ===== UNIT END 004308f8_Power_GetThreshold ===== */
/* ===== UNIT BEGIN 00430908_Power_SetThreshold BYTES=1082 SHA256=3ef33807be286e8e83a0a946766bcd314650ed805b53f1147753ed9af9b0a7dd ===== */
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



/* ===== UNIT END 00430908_Power_SetThreshold ===== */
/* ===== UNIT BEGIN 004309e4_Power_GetPowerBuffer BYTES=116 SHA256=37939afe85e087068250077895073b357b5ff3f625345993f32a874981809367 ===== */
/* 004309e4 Power_GetPowerBuffer */

undefined4 Power_GetPowerBuffer(void)

{
  return g_power_mgr_calc_buffer;
}



/* ===== UNIT END 004309e4_Power_GetPowerBuffer ===== */
/* ===== UNIT BEGIN 004309f4_PowerResetPowerBuffer BYTES=516 SHA256=598c8ba7f2a3b71ae0dee11051b37a467e94ed90d9f2ea335e8612e3f41dc42d ===== */
/* 004309f4 PowerResetPowerBuffer */

void PowerResetPowerBuffer(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define reset_resp (*( undefined1 (*)[8] )( __frame + 0 ))
  g_power_mgr_calc_buffer = __floatsisf((int)g_power_mgr_calc_limit);
  reset_resp[0] = 0;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1806,reset_resp,1);
  return;
}



/* ===== UNIT END 004309f4_PowerResetPowerBuffer ===== */
/* ===== UNIT BEGIN 00430a78_PowerSetL2PowerBuffer BYTES=839 SHA256=f23b374d1e1d9af06039bd5f8680b394eb933e7cac29d8f77701564a739b2b8b ===== */
/* 00430a78 PowerSetL2PowerBuffer */

void PowerSetL2PowerBuffer(void)

{
  uint align_off;
  uint *p_align_word;
  uint float_bits;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6168];
#define l2_payload (*( undefined1 * )( __frame + 0 ))
  undefined1 l2_float_bytes [11];
  
  l2_payload = 0;
  float_bits = HOST_ENDIAN_FLOAT();
  align_off = (uint)l2_float_bytes & 3;
  p_align_word = (uint *)(l2_float_bytes + -align_off);
  *p_align_word = *p_align_word & -1 << (4 - align_off) * 8 | float_bits >> align_off * 8;
  l2_float_bytes._3_4_ = l2_float_bytes._3_4_ & 0xffffff | float_bits << 0x18;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1808,&l2_payload,5);
  return;
}



/* ===== UNIT END 00430a78_PowerSetL2PowerBuffer ===== */
/* ===== UNIT BEGIN 00430aec_Power_GetHurtPercent BYTES=210 SHA256=20214268bf458bb937a18db4e5bdf487345ddd832c59a00de11ba6994a929cd2 ===== */
/* 00430aec Power_GetHurtPercent */

undefined4 Power_GetHurtPercent(void)

{
  undefined4 hurt_percent;
  
  hurt_percent = g_power_mgr_hurt_percent;
  g_power_mgr_hurt_percent = 0;
  return hurt_percent;
}



/* ===== UNIT END 00430aec_Power_GetHurtPercent ===== */
/* ===== UNIT BEGIN 00430b04_Power_GetCurrent BYTES=105 SHA256=581628c3d13b32b14aacf5e53ed1ba3e1cf874603b7b5fa6a67710d74b705307 ===== */
/* 00430b04 Power_GetCurrent */

undefined4 Power_GetCurrent(void)

{
  return g_power_mgr_current0;
}



/* ===== UNIT END 00430b04_Power_GetCurrent ===== */
/* ===== UNIT BEGIN 00430b14_Power_GetVoltage BYTES=105 SHA256=d54d886f0d6258ca341021ed174a10556208853181fcbb67a5ce5fce8ad5fda6 ===== */
/* 00430b14 Power_GetVoltage */

undefined4 Power_GetVoltage(void)

{
  return g_power_mgr_voltage0;
}



/* ===== UNIT END 00430b14_Power_GetVoltage ===== */
/* ===== UNIT BEGIN 00430b30_Shooter_CalcInit BYTES=1513 SHA256=7cabd827a9cfdb0d0d28fdb8a6097512828074822177647b8780b50250ff4265 ===== */
/* 00430b30 Shooter_CalcInit */

/* Heat/speed/frequency tables use one 36-byte row per shooter. */
#define k_shooter_heat_row_stride 0x24

void Shooter_CalcInit(uint shooter_id,undefined2 *heat_cfg,undefined4 *speed_cfg,undefined4 *freq_cfg)

{
  int tab_offset;
  int tab_idx;
  int cfg_off;
  int entry_idx;
  undefined2 freq_threshold;
  
  tab_offset = (shooter_id & 0xff) * k_shooter_heat_row_stride;
  *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = 0;
  *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = 0;
  (&g_shooter_heat_ratio_tab)[tab_offset] = *(undefined1 *)(heat_cfg + 8);
  *(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset) = *(undefined2 *)((int)heat_cfg + 0x11);
  *(undefined2 *)(&g_shooter_heat_threshold_tab + tab_offset) = *heat_cfg;
  *(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset) = *speed_cfg;
  entry_idx = 0;
  do {
    cfg_off = entry_idx + 6;
    tab_idx = entry_idx + tab_offset;
    entry_idx = entry_idx + 1;
    (&g_shooter_speed_thr0_tab)[tab_idx] = *(undefined1 *)((int)speed_cfg + cfg_off);
  } while (entry_idx != 6);
  tab_offset = (shooter_id & 0xff) * k_shooter_heat_row_stride;
  freq_threshold = __fixsfsi(*freq_cfg);
  *(undefined2 *)(&g_shooter_freq_threshold_tab + tab_offset) = freq_threshold;
  entry_idx = 0;
  do {
    cfg_off = entry_idx + 6;
    tab_idx = entry_idx + tab_offset;
    entry_idx = entry_idx + 1;
    (&g_shooter_freq_thr0_tab)[tab_idx] = *(undefined1 *)((int)freq_cfg + cfg_off);
  } while (entry_idx != 6);
  return;
}



/* ===== UNIT END 00430b30_Shooter_CalcInit ===== */
/* ===== UNIT BEGIN 00430c30_Shooter_DetectShoot BYTES=5491 SHA256=e60b48edf5d3d4828cf3404804a2cbc94f2ad0c36f274a390aa0c6abf2c03f38 ===== */
/* 00430c30 Shooter_DetectShoot */

/* Heat/speed/frequency tables use one 36-byte row per shooter. */
#define k_shooter_heat_row_stride 0x24

uint Shooter_DetectShoot(uint shooter_id,int shoot_state)

{
  int tab_offset;
  undefined4 heat_threshold2_f;
  int cmp_result;
  undefined4 value_f;
  undefined1 hurt_level;
  uint hurt_flags;
  uint shooter_index;
  undefined4 speed_f;
  
  /* Returned hurt_flags: bit1 = speed hurt, bit2 = overheat, bit4 = frequency hurt.
     shoot_state+2 is the remaining speed budget, +6 the frequency budget. */
  shooter_index = shooter_id & 0xff;
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  heat_threshold2_f = __floatsisf((int)*(short_u *)(&g_shooter_heat_threshold_tab + tab_offset));
  heat_threshold2_f = __addsf3(heat_threshold2_f,heat_threshold2_f);
  cmp_result = __gtsf2(*(undefined4 *)(shoot_state + 2),0);
  if (cmp_result < 1) {
    return 0;
  }
  speed_f = *(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset);
  if ((shooter_id & 1) == 0) {
    value_f = __addsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),k_common_scale_ten_f);
    *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = value_f;
    cmp_result = __gtsf2(speed_f,0);
    if (cmp_result < 1) goto LAB_00430ce0;
    value_f = *(undefined4 *)(shoot_state + 2);
    cmp_result = __gtsf2(value_f,speed_f);
    if (cmp_result < 1) goto LAB_00430ce0;
    speed_f = __subsf3(value_f,speed_f);
    *(undefined4 *)(shoot_state + 2) = speed_f;
    value_f = __floatsisf((&g_shooter_speed_thr2_tab)[tab_offset]);
    cmp_result = __gesf2(speed_f,value_f);
    if (-1 < cmp_result) {
LAB_00430df4:
      hurt_level = (&g_shooter_speed_val2_tab)[tab_offset];
      goto LAB_00430e50;
    }
    value_f = __floatsisf((&g_shooter_speed_thr1_tab)[tab_offset]);
    cmp_result = __gesf2(speed_f,value_f);
    if (-1 < cmp_result) goto LAB_00430e20;
LAB_00430e2c:
    value_f = __floatsisf((&g_shooter_speed_thr0_tab)[tab_offset]);
    cmp_result = __gtsf2(speed_f,value_f);
    if (0 < cmp_result) {
      hurt_level = (&g_shooter_speed_val0_tab)[tab_offset];
      goto LAB_00430e50;
    }
LAB_00430e5c:
    hurt_flags = 1;
  }
  else {
    value_f = __addsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),k_common_percent_scale_100);
    *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = value_f;
    cmp_result = __gtsf2(speed_f,0);
    if (0 < cmp_result) {
      value_f = *(undefined4 *)(shoot_state + 2);
      cmp_result = __gtsf2(value_f,speed_f);
      if (0 < cmp_result) {
        speed_f = __subsf3(value_f,speed_f);
        *(undefined4 *)(shoot_state + 2) = speed_f;
        speed_f = __mulsf3(speed_f,k_common_percent_scale_100);
        speed_f = __divsf3(speed_f,*(undefined4 *)(&g_shooter_speed_threshold_tab + tab_offset));
        *(undefined4 *)(shoot_state + 2) = speed_f;
        value_f = __floatsisf((&g_shooter_speed_thr2_tab)[tab_offset]);
        cmp_result = __gtsf2(speed_f,value_f);
        if (0 < cmp_result) goto LAB_00430df4;
        value_f = __floatsisf((&g_shooter_speed_thr1_tab)[tab_offset]);
        cmp_result = __gtsf2(speed_f,value_f);
        if (cmp_result < 1) goto LAB_00430e2c;
LAB_00430e20:
        hurt_level = (&g_shooter_speed_val1_tab)[tab_offset];
LAB_00430e50:
        speed_f = __floatunsisf(hurt_level);
        *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = speed_f;
        goto LAB_00430e5c;
      }
    }
LAB_00430ce0:
    hurt_flags = 0;
  }
  cmp_result = __gtsf2(heat_threshold2_f,0);
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  if (0 < cmp_result) {
    speed_f = *(undefined4 *)(&g_shooter_heat_tab + tab_offset);
    cmp_result = __gtsf2(speed_f,heat_threshold2_f);
    if (0 < cmp_result) {
      hurt_flags = hurt_flags | 2;
      value_f = __floatsisf((int)*(short_u *)(&g_shooter_heat_threshold_tab + tab_offset));
      speed_f = __subsf3(speed_f,value_f);
      speed_f = __divsf3(speed_f,k_shooter_heat_div_2_5);
      *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = speed_f;
      *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = heat_threshold2_f;
    }
  }
  tab_offset = shooter_index * k_shooter_heat_row_stride;
  if (*(short_u *)(&g_shooter_freq_threshold_tab + tab_offset) < 1) {
    return hurt_flags;
  }
  speed_f = *(undefined4 *)(shoot_state + 6);
  heat_threshold2_f = __floatsisf();
  cmp_result = __gtsf2(speed_f,heat_threshold2_f);
  if (cmp_result < 1) {
    return hurt_flags;
  }
  heat_threshold2_f = __subsf3(speed_f,heat_threshold2_f);
  *(undefined4 *)(shoot_state + 6) = heat_threshold2_f;
  speed_f = __floatsisf((&g_shooter_freq_thr2_tab)[tab_offset]);
  cmp_result = __gesf2(heat_threshold2_f,speed_f);
  if (cmp_result < 0) {
    speed_f = __floatsisf((&g_shooter_freq_thr1_tab)[tab_offset]);
    cmp_result = __gesf2(heat_threshold2_f,speed_f);
    if (cmp_result < 0) {
      speed_f = __floatsisf((&g_shooter_freq_thr0_tab)[tab_offset]);
      cmp_result = __gtsf2(heat_threshold2_f,speed_f);
      if (cmp_result < 1) goto LAB_00430fac;
      hurt_level = (&g_shooter_freq_val0_tab)[tab_offset];
    }
    else {
      hurt_level = (&g_shooter_freq_val1_tab)[tab_offset];
    }
  }
  else {
    hurt_level = (&g_shooter_freq_val2_tab)[tab_offset];
  }
  heat_threshold2_f = __floatunsisf(hurt_level);
  heat_threshold2_f = __addsf3(*(undefined4 *)(&g_shooter_hurt_tab + tab_offset),heat_threshold2_f);
  *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = heat_threshold2_f;
LAB_00430fac:
  return hurt_flags | 4;
}



/* ===== UNIT END 00430c30_Shooter_DetectShoot ===== */
/* ===== UNIT BEGIN 00430fec_Shooter_HeatCD BYTES=1556 SHA256=9c980df1e0c5a779706b5c1dc5ad07a44032ad9d2e7f3f10695905957473e04f ===== */
/* 00430fec Shooter_HeatCD */

undefined4 Shooter_HeatCD(uint shooter_id,char double_cd)

{
  undefined4 hurt_flags;
  int cmp_result;
  undefined4 heat_ratio_f;
  int tab_offset;
  undefined4 heat_f;
  
  shooter_id = shooter_id & 0xff;
  tab_offset = shooter_id * 0x24;
  if (0 < *(short_u *)(&g_shooter_heat_threshold_tab + tab_offset)) {
    heat_f = *(undefined4 *)(&g_shooter_heat_tab + tab_offset);
    hurt_flags = __floatsisf();
    cmp_result = __gtsf2(heat_f,hurt_flags);
    if (0 < cmp_result) {
      heat_f = __subsf3(heat_f,hurt_flags);
      hurt_flags = 2;
      heat_f = __mulsf3(heat_f,k_power_mgr_scale_0_1);
      heat_f = __divsf3(heat_f,k_shooter_heat_div_2_5);
      *(undefined4 *)(&g_shooter_hurt_tab + tab_offset) = heat_f;
      goto LAB_0043109c;
    }
  }
  hurt_flags = 0;
LAB_0043109c:
  tab_offset = shooter_id * 0x24;
  if (double_cd == '\0') {
    heat_f = __floatunsisf(*(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset));
  }
  else {
    heat_f = __floatunsisf(*(undefined2 *)(&g_shooter_heat_cd_tab + tab_offset));
    heat_f = __addsf3(heat_f,heat_f);
  }
  heat_ratio_f = __floatsisf((&g_shooter_heat_ratio_tab)[tab_offset]);
  heat_f = __divsf3(heat_f,heat_ratio_f);
  heat_f = __subsf3(*(undefined4 *)(&g_shooter_heat_tab + tab_offset),heat_f);
  *(undefined4 *)(&g_shooter_heat_tab + tab_offset) = heat_f;
  tab_offset = __ltsf2(*(undefined4 *)(&g_shooter_heat_tab + shooter_id * 0x24),0);
  if (tab_offset < 0) {
    *(undefined4 *)(&g_shooter_heat_tab + shooter_id * 0x24) = 0;
  }
  return hurt_flags;
}



/* ===== UNIT END 00430fec_Shooter_HeatCD ===== */
/* ===== UNIT BEGIN 00431148_Shooter_GetHeat BYTES=159 SHA256=5c26f7696e42ea375a078ffdf40654b4bf809bfd0fe1c27120ade9e874d75476 ===== */
/* 00431148 Shooter_GetHeat */

undefined4 Shooter_GetHeat(uint shooter_id)

{
  return *(undefined4 *)(&g_shooter_heat_tab + (shooter_id & 0xff) * 0x24);
}



/* ===== UNIT END 00431148_Shooter_GetHeat ===== */
/* ===== UNIT BEGIN 00431170_Shooter_GetHeatThreshold BYTES=182 SHA256=6a3c03516649235280ba465aa3eba6ebacb3fa809440494f6b6e212a775c5ca3 ===== */
/* 00431170 Shooter_GetHeatThreshold */

int Shooter_GetHeatThreshold(uint shooter_id)

{
  return (int)*(short_u *)(&g_shooter_heat_threshold_tab + (shooter_id & 0xff) * 0x24);
}



/* ===== UNIT END 00431170_Shooter_GetHeatThreshold ===== */
/* ===== UNIT BEGIN 00431198_Shooter_SetHeatThreshold BYTES=217 SHA256=7ed6bce0de243b3126d521e7a9de2b9f44b05ea8067e792adef1374534d2b003 ===== */
/* 00431198 Shooter_SetHeatThreshold */

void Shooter_SetHeatThreshold(uint shooter_id,undefined2 threshold)

{
  *(undefined2 *)(&g_shooter_heat_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}



/* ===== UNIT END 00431198_Shooter_SetHeatThreshold ===== */
/* ===== UNIT BEGIN 004311bc_Shooter_GetSpeedThreshold BYTES=190 SHA256=22b766bf1fe773d3f3d717569e85fa23419ed8749d31b27d2347645832dff12a ===== */
/* 004311bc Shooter_GetSpeedThreshold */

undefined4 Shooter_GetSpeedThreshold(uint shooter_id)

{
  return *(undefined4 *)(&g_shooter_speed_threshold_tab + (shooter_id & 0xff) * 0x24);
}



/* ===== UNIT END 004311bc_Shooter_GetSpeedThreshold ===== */
/* ===== UNIT BEGIN 004311e4_Shooter_SetSpeedThreshold BYTES=220 SHA256=802be2e88db4bb92c166b04dad3ebf3c0f355d9e67d92c809efd373603eb1034 ===== */
/* 004311e4 Shooter_SetSpeedThreshold */

void Shooter_SetSpeedThreshold(uint shooter_id,undefined4 threshold)

{
  *(undefined4 *)(&g_shooter_speed_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}



/* ===== UNIT END 004311e4_Shooter_SetSpeedThreshold ===== */
/* ===== UNIT BEGIN 00431208_Shooter_GetFreqThreshold BYTES=182 SHA256=6d833dcad9a3c3a92cb8e0d2b00507d0cb00122931ea4e647453bb2caefcd80f ===== */
/* 00431208 Shooter_GetFreqThreshold */

int Shooter_GetFreqThreshold(uint shooter_id)

{
  return (int)*(short_u *)(&g_shooter_freq_threshold_tab + (shooter_id & 0xff) * 0x24);
}



/* ===== UNIT END 00431208_Shooter_GetFreqThreshold ===== */
/* ===== UNIT BEGIN 00431230_Shooter_SetFreqThreshold BYTES=217 SHA256=8f75e2bee636bb5591cfa7459d2082e96eefa722da4d14017048e02700e5db2e ===== */
/* 00431230 Shooter_SetFreqThreshold */

void Shooter_SetFreqThreshold(uint shooter_id,undefined2 threshold)

{
  *(undefined2 *)(&g_shooter_freq_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}



/* ===== UNIT END 00431230_Shooter_SetFreqThreshold ===== */
/* ===== UNIT BEGIN 00431254_Shooter_GetHurtPercent BYTES=307 SHA256=bd9012f50ae93cafc678621bd6822a946c97dedacbc2f3bb1685f62cafb64031 ===== */
/* 00431254 Shooter_GetHurtPercent */

undefined4 Shooter_GetHurtPercent(uint shooter_id)

{
  undefined4 hurt_percent;
  
  hurt_percent = *(undefined4 *)(&g_shooter_hurt_tab + (shooter_id & 0xff) * 0x24);
  *(undefined4 *)(&g_shooter_hurt_tab + (shooter_id & 0xff) * 0x24) = 0;
  return hurt_percent;
}



/* ===== UNIT END 00431254_Shooter_GetHurtPercent ===== */
