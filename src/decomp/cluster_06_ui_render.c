/* Cluster: ui_render
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00422220_FUN_00422220 BYTES=271 SHA256=08662c8c8676fd2c93597043702258d07785d3cff2ec3de09d1ddd0af6242c07 ===== */
/* 00422220 light_manager_shooter_heat_timer0_cb (was FUN_00422220) */
void light_manager_shooter_heat_timer0_cb(void) __asm__("FUN_00422220");
void light_manager_shooter_heat_timer0_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffd;
  return;
}



/* ===== UNIT END 00422220_FUN_00422220 ===== */
/* ===== UNIT BEGIN 00422238_FUN_00422238 BYTES=271 SHA256=7bd23660c8645e3a6bc73f3ce9f85125f58f31728f60030eb7be53c703b2028b ===== */
/* 00422238 light_manager_shooter_heat_timer1_cb (was FUN_00422238) */
void light_manager_shooter_heat_timer1_cb(void) __asm__("FUN_00422238");
void light_manager_shooter_heat_timer1_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfff7;
  return;
}



/* ===== UNIT END 00422238_FUN_00422238 ===== */
/* ===== UNIT BEGIN 00422250_FUN_00422250 BYTES=271 SHA256=a17f77145464dc016222440a9af3365e8747e3b32fbd790d93a34529ebcf31c7 ===== */
/* 00422250 light_manager_shooter_heat_timer2_cb (was FUN_00422250) */
void light_manager_shooter_heat_timer2_cb(void) __asm__("FUN_00422250");
void light_manager_shooter_heat_timer2_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
  return;
}



/* ===== UNIT END 00422250_FUN_00422250 ===== */
/* ===== UNIT BEGIN 00422270_FUN_00422270 BYTES=727 SHA256=5ed0d14120af5dfb52e18674c5b4dc40ff0e48ee83ee4fcb2f1ac7316d371762 ===== */
/* 00422270 light_manager_forward_cmd_0x1502_cb (was FUN_00422270) */
/* file-local light command constant */
#define k_cmd_light_forward_0x1502 0x1502 /* command id forwarded to the light modules */

void light_manager_forward_cmd_0x1502_cb(undefined4 event_id,int payload) __asm__("FUN_00422270");
void light_manager_forward_cmd_0x1502_cb(undefined4 event_id,int payload)

{
  undefined1 sendcfg_req_buf [24];
  
  g_light_1502_last_byte = *(undefined1 *)(payload + 0xf);
  protocol_sendcfg_receiver(sendcfg_req_buf,5,7,0x1f);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_send(sendcfg_req_buf,k_cmd_light_forward_0x1502,&g_light_1502_last_byte,1);
  return;
}



/* ===== UNIT END 00422270_FUN_00422270 ===== */
/* ===== UNIT BEGIN 004222e4_FUN_004222e4 BYTES=1063 SHA256=e0c48e70e5625d43c866b55276ba91416188ec347a400510dd1d454b9009b07c ===== */
/* 004222e4 light_manager_send_color_cmd_0x2b (was FUN_004222e4) */
/* file-local light command constant */
#define k_cmd_light_color_0x2b 0x2b /* per-channel color command id */

void light_manager_send_color_cmd_0x2b(undefined4 sendcfg_ctx,undefined4 color_word,undefined1 channel) __asm__("FUN_004222e4");
void light_manager_send_color_cmd_0x2b(undefined4 sendcfg_ctx,undefined4 color_word,undefined1 channel)

{
  unsigned char __pad16[16]; unsigned char __frame[59];
#define color_cmd_b0 (*( undefined1 * )( __frame + 0 ))
#define color_cmd_b1 (*( undefined1 * )( __frame + 1 ))
#define color_cmd_b2 (*( undefined1 * )( __frame + 2 ))
#define color_cmd_b3 (*( undefined1 * )( __frame + 3 ))

  color_cmd_b1 = (undefined1)((uint)color_word >> 0x18);
  color_cmd_b3 = (undefined1)((uint)color_word >> 8);
  color_cmd_b2 = (undefined1)((uint)color_word >> 0x10);
  color_cmd_b0 = channel;
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_cmd_light_color_0x2b,&color_cmd_b0,4);
  return;
}



/* ===== UNIT END 004222e4_FUN_004222e4 ===== */
/* ===== UNIT BEGIN 00422358_FUN_00422358 BYTES=1116 SHA256=dba76cbe4609386a980ee018547800f0374e0a1a35e59dccb8dd8625d448ec39 ===== */
/* 00422358 light_manager_blink_bullet_test_ch4 (was FUN_00422358) */
/* WARNING: Removing unreachable block (ram,0x00422380) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between color updates */

void light_manager_blink_bullet_test_ch4(void) __asm__("FUN_00422358");
void light_manager_blink_bullet_test_ch4(void)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define color_word (*( undefined4 * )( __frame + 0 ))
  color_word = CONCAT22(1,color_word._2_2_) & 0xffff00ff;
  if (g_light_fx_tick_d % k_light_blink_interval == 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 00422358_FUN_00422358 ===== */
/* ===== UNIT BEGIN 00422430_FUN_00422430 BYTES=1390 SHA256=7698ebe1319f9979e6c9cf0663cac4b4decc48a52a94f3e6f9877ba5656641b9 ===== */
/* 00422430 light_manager_blink_ir_recv_ch4 (was FUN_00422430) */
/* color_word: active or dark color sent to channel 4 */

void light_manager_blink_ir_recv_ch4(void) __asm__("FUN_00422430");
void light_manager_blink_ir_recv_ch4(void)

{
  int color_word;
  undefined1 sendcfg_req_buf [28];
  
  if ((g_light_fx_tick_d & 1) == 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    color_word = g_light_active_color;
  }
  else {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    color_word = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
  }
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
  if (1 < g_light_fx_tick_d) {
    g_light_effect_mask = g_light_effect_mask & 0xfeffffff;
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 00422430_FUN_00422430 ===== */
/* ===== UNIT BEGIN 00422598_FUN_00422598 BYTES=900 SHA256=dd795c7da4680f6eb582809fd2cc42b173573bd866f960f7dc66021bce518db2 ===== */
/* 00422598 light_manager_flash_dark_ch4 (was FUN_00422598) */
/* color_word: dark color sent to channel 4 */

void light_manager_flash_dark_ch4(void) __asm__("FUN_00422598");
void light_manager_flash_dark_ch4(void)

{
  int color_word;
  undefined1 sendcfg_req_buf [28];
  
  if (g_light_fx_tick_d == 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    color_word = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 00422598_FUN_00422598 ===== */
/* ===== UNIT BEGIN 00422678_FUN_00422678 BYTES=560 SHA256=ddff03e2c7eb8d4da66de68ab832bd35547cad60132d73abde1aafa8cc44fe3f ===== */
/* 00422678 light_manager_flash_white_ch2 (was FUN_00422678) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_flash_white_ch2(void) __asm__("FUN_00422678");
void light_manager_flash_white_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 3) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,LIGHT_WHITE,1);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422678_FUN_00422678 ===== */
/* ===== UNIT BEGIN 004226f0_FUN_004226f0 BYTES=1238 SHA256=af932789e66f324302ef1820671f17a616323db73680989baac72acfc1af24a6 ===== */
/* 004226f0 light_manager_flash_dim_team_ch4 (was FUN_004226f0) */
/* color_word: dimmed team color; sendcfg_req_buf: command scratch */

void light_manager_flash_dim_team_ch4(void) __asm__("FUN_004226f0");
void light_manager_flash_dim_team_ch4(void)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define color_word (*( undefined4 * )( __frame + 0 ))
  if (g_light_fx_tick_d < 3) {
    color_word = CONCAT13(g_light_active_color._0_1_ >> 4,
                        CONCAT12(g_light_active_color._1_1_ >> 4,
                                 CONCAT11(g_light_active_color._2_1_ >> 4,(undefined1)color_word)));
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 004226f0_FUN_004226f0 ===== */
/* ===== UNIT BEGIN 004227f8_FUN_004227f8 BYTES=645 SHA256=2003d9c8959921022e8bc68cd34cde32ae9b9098d8af0153ca538282d53b811f ===== */
/* 004227f8 light_manager_flash_dark_ch3 (was FUN_004227f8) */
/* sendcfg_req_buf: scratch buffer for channel-3 color commands */

void light_manager_flash_dark_ch3(void) __asm__("FUN_004227f8");
void light_manager_flash_dark_ch3(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c < 3) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}



/* ===== UNIT END 004227f8_FUN_004227f8 ===== */
/* ===== UNIT BEGIN 0042288c_FUN_0042288c BYTES=1804 SHA256=3804807f13761de77b3aad3bd4f06fa16e59fa1cf41912ffbb60fed30e1d4e65 ===== */
/* 0042288c light_manager_pulse_heat_ch4 (was FUN_0042288c) */
/* WARNING: Removing unreachable block (ram,0x004228ac) */

/* file-local light constants */
#define k_light_blink_interval 10 /* effect ticks per pulse cycle */
#define k_light_pulse_half_span 5 /* midpoint of the pulse cycle */
#define k_light_brightness_scale 0x80 /* full-scale pulse brightness */

void light_manager_pulse_heat_ch4(void) __asm__("FUN_0042288c");
void light_manager_pulse_heat_ch4(void)

{
  uint sign_bit;
  undefined4 brightness_f;
  undefined1 brightness;
  uint pulse_offset;
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define color_word (*( undefined4 * )( __frame + 0 ))
  pulse_offset = g_light_fx_tick_d % k_light_blink_interval - k_light_pulse_half_span;
  sign_bit = (int)pulse_offset >> 0x1f;
  brightness_f = __floatsisf(((sign_bit ^ pulse_offset) - sign_bit) * k_light_brightness_scale);
  brightness_f = __divsf3(brightness_f,k_common_scale_ten_f);
  brightness = __fixunssfsi(brightness_f);
  color_word._1_3_ = (uint3)CONCAT11(brightness,(undefined1)color_word);
  color_word = CONCAT13(brightness,color_word._1_3_);
  if ((g_light_shooter_fx_mask & 1) != 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
  }
  if ((g_light_shooter_fx_mask & 4) != 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
  }
  if ((g_light_shooter_fx_mask & 0x10) != 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 0042288c_FUN_0042288c ===== */
/* ===== UNIT BEGIN 004229d0_FUN_004229d0 BYTES=921 SHA256=e754ab343cf726f53993d83d00b0226a16def58557e660a62f244e91433245b7 ===== */
/* 004229d0 light_manager_send_color_cmd_6 (was FUN_004229d0) */
/* file-local light command constant */
#define k_cmd_light_color_6 6 /* light color command id 6 */

void light_manager_send_color_cmd_6(undefined4 sendcfg_ctx,undefined4 color_word) __asm__("FUN_004229d0");
void light_manager_send_color_cmd_6(undefined4 sendcfg_ctx,undefined4 color_word)

{
  unsigned char __pad16[16]; unsigned char __frame[40];
#define color_cmd_b0 (*( undefined1 * )( __frame + 0 ))
#define color_cmd_b1 (*( undefined1 * )( __frame + 1 ))
#define color_cmd_b2 (*( undefined1 * )( __frame + 2 ))

  color_cmd_b0 = (undefined1)((uint)color_word >> 0x18);
  color_cmd_b2 = (undefined1)((uint)color_word >> 8);
  color_cmd_b1 = (undefined1)((uint)color_word >> 0x10);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_cmd_light_color_6,&color_cmd_b0,4);
  return;
}



/* ===== UNIT END 004229d0_FUN_004229d0 ===== */
/* ===== UNIT BEGIN 00422a40_FUN_00422a40 BYTES=877 SHA256=cea71d7bd5f34dbeab1d4e4ced39dd90b9681a9f29e9544397e968fcd5f747e9 ===== */
/* 00422a40 light_manager_pulse_purple_ch3 (was FUN_00422a40) */
/* WARNING: Removing unreachable block (ram,0x00422aa8) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between purple pulses */

void light_manager_pulse_purple_ch3(void) __asm__("FUN_00422a40");
void light_manager_pulse_purple_ch3(void)

{
  undefined1 sendcfg_req_buf [28];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    light_manager_send_color_cmd_6(sendcfg_req_buf,g_light_active_color);
  }
  if (g_light_fx_tick_c % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_6(sendcfg_req_buf,LIGHT_PURPLE);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}



/* ===== UNIT END 00422a40_FUN_00422a40 ===== */
/* ===== UNIT BEGIN 00422af4_FUN_00422af4 BYTES=764 SHA256=67ec5a87e452f459fbca3002f0dc58059b14a31a85dacd7245c534e04b89e44c ===== */
/* 00422af4 light_manager_send_reset_cmd_0x1162 (was FUN_00422af4) */
/* file-local light command constant */
#define k_cmd_light_reset_0x1162 0x1162 /* per-channel reset command id */

void light_manager_send_reset_cmd_0x1162(undefined1 channel) __asm__("FUN_00422af4");
void light_manager_send_reset_cmd_0x1162(undefined1 channel)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define channel_payload (*( undefined1 (*)[12] )( __frame + 0 ))
  channel_payload[0] = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_reset_0x1162,channel_payload,1);
  return;
}



/* ===== UNIT END 00422af4_FUN_00422af4 ===== */
/* ===== UNIT BEGIN 00422b5c_FUN_00422b5c BYTES=921 SHA256=4c8a0b4a0edb68c36c6265958336fe4e0e0ba66129225d891f6b231529a3d364 ===== */
/* 00422b5c light_manager_send_color_cmd_5 (was FUN_00422b5c) */
/* file-local light command constant */
#define k_cmd_light_color_5 5 /* light color command id 5 */

void light_manager_send_color_cmd_5(undefined4 sendcfg_ctx,undefined4 color_word) __asm__("FUN_00422b5c");
void light_manager_send_color_cmd_5(undefined4 sendcfg_ctx,undefined4 color_word)

{
  unsigned char __pad16[16]; unsigned char __frame[40];
#define color_cmd_b0 (*( undefined1 * )( __frame + 0 ))
#define color_cmd_b1 (*( undefined1 * )( __frame + 1 ))
#define color_cmd_b2 (*( undefined1 * )( __frame + 2 ))

  color_cmd_b0 = (undefined1)((uint)color_word >> 0x18);
  color_cmd_b2 = (undefined1)((uint)color_word >> 8);
  color_cmd_b1 = (undefined1)((uint)color_word >> 0x10);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_cmd_light_color_5,&color_cmd_b0,4);
  return;
}



/* ===== UNIT END 00422b5c_FUN_00422b5c ===== */
/* ===== UNIT BEGIN 00422bcc_FUN_00422bcc BYTES=655 SHA256=889cb12766b96c2dab4bb4fe796fd28b71df14de2e8fcce2a36118f5d7dd712c ===== */
/* 00422bcc light_manager_flash_lights_off_ch2 (was FUN_00422bcc) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_flash_lights_off_ch2(void) __asm__("FUN_00422bcc");
void light_manager_flash_lights_off_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 3) {
    light_manager_send_color_cmd_5(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422bcc_FUN_00422bcc ===== */
/* ===== UNIT BEGIN 00422c5c_FUN_00422c5c BYTES=561 SHA256=1cd5fb2f93a4503724fa23fff96ff3029fb4e26a0e2bea7707c8b25da037f6f7 ===== */
/* 00422c5c light_manager_flash_team_ch2 (was FUN_00422c5c) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_flash_team_ch2(void) __asm__("FUN_00422c5c");
void light_manager_flash_team_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 3) {
    light_manager_send_color_cmd_5(sendcfg_req_buf,g_light_active_color);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422c5c_FUN_00422c5c ===== */
/* ===== UNIT BEGIN 00422cd0_FUN_00422cd0 BYTES=649 SHA256=e09f2cbc91a61a4477a3043c3df63f9c8fa9fcdc87f3604b451d65ae550f8bb2 ===== */
/* 00422cd0 light_manager_flash_hit_dark_ch2 (was FUN_00422cd0) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_flash_hit_dark_ch2(void) __asm__("FUN_00422cd0");
void light_manager_flash_hit_dark_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 3) {
    light_manager_send_color_cmd_5(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422cd0_FUN_00422cd0 ===== */
/* ===== UNIT BEGIN 00422d60_FUN_00422d60 BYTES=804 SHA256=e39eab90473007061580acf1c93e8ad2e895415765a97876fed415a6945aadcc ===== */
/* 00422d60 light_manager_blink_team_ch2 (was FUN_00422d60) */
/* sendcfg_req_buf: scratch buffer for channel-2 color commands */

void light_manager_blink_team_ch2(void) __asm__("FUN_00422d60");
void light_manager_blink_team_ch2(void)

{
  undefined1 sendcfg_req_buf [24];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b < 2) {
    light_manager_send_color_cmd_5(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if ((g_light_fx_tick_b == 2) && (light_manager_send_color_cmd_5(sendcfg_req_buf,g_light_active_color), 1 < g_light_fx_tick_b)) {
    g_light_fx_tick_b = 0;
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422d60_FUN_00422d60 ===== */
/* ===== UNIT BEGIN 00422e28_FUN_00422e28 BYTES=784 SHA256=d2a4adf0ece87015c77c342418c0f4948d3e1264f599160db5a12d421ca5e3f1 ===== */
/* 00422e28 light_manager_show_steady_team_ch2 (was FUN_00422e28) */
/* WARNING: Removing unreachable block (ram,0x00422e64) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between color updates */

void light_manager_show_steady_team_ch2(void) __asm__("FUN_00422e28");
void light_manager_show_steady_team_ch2(void)

{
  undefined1 sendcfg_req_buf [28];
  
  protocol_sendcfg_receiver(sendcfg_req_buf,4,0,0);
  if (g_light_fx_tick_b % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    light_manager_send_color_cmd_5(sendcfg_req_buf,g_light_active_color);
  }
  g_light_fx_tick_b = g_light_fx_tick_b + 1;
  if (g_light_fx_tick_b == -1) {
    g_light_fx_tick_b = 1;
  }
  return;
}



/* ===== UNIT END 00422e28_FUN_00422e28 ===== */
/* ===== UNIT BEGIN 00422ec0_FUN_00422ec0 BYTES=1338 SHA256=94b24eabcddc872012ac11f0816f1cc1320f71c5c1f8c72d81f38ca4701a1358 ===== */
/* 00422ec0 light_manager_shooter_speed_heat_cb (was FUN_00422ec0) */
/* file-local light constant */
#define k_shooter_heat_hold_ms 600 /* hit-light hold time after an over-speed shot */

void light_manager_shooter_speed_heat_cb(undefined4 event_id,int payload) __asm__("FUN_00422ec0");
void light_manager_shooter_speed_heat_cb(undefined4 event_id,int payload)

{
  undefined4 speed_f;
  undefined4 threshold_f;
  int cmp_result;
  uint heat_index;
  
  heat_index = *(byte *)(payload + 9) & 0x1f;
  if (heat_index < 3) {
    speed_f = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x10));
    threshold_f = Shooter_GetSpeedThreshold(heat_index);
    cmp_result = __gtsf2(speed_f,threshold_f);
    if (0 < cmp_result) {
      speed_f = Shooter_GetSpeedThreshold(heat_index);
      cmp_result = __gtsf2(speed_f,0);
      if (0 < cmp_result) {
        stimer_set_period_ms((&g_light_shooter_timer_0)[heat_index],k_shooter_heat_hold_ms);
        stimer_reset((&g_light_shooter_timer_0)[heat_index]);
        if (heat_index == 1) {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 8;
        }
        else if (heat_index == 2) {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 0x20;
        }
        else {
          g_light_shooter_fx_mask = g_light_shooter_fx_mask | 2;
        }
      }
    }
  }
  return;
}



/* ===== UNIT END 00422ec0_FUN_00422ec0 ===== */
/* ===== UNIT BEGIN 00422fb0_FUN_00422fb0 BYTES=1570 SHA256=9e9bfc6f1e04fbc2d780cd3399b690f2cf351327c306728f2ad77decca2ba7d6 ===== */
/* 00422fb0 light_manager_blink_team_white_ch3 (was FUN_00422fb0) */
/* WARNING: Removing unreachable block (ram,0x00422fe8) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between blink updates */

void light_manager_blink_team_white_ch3(void) __asm__("FUN_00422fb0");
void light_manager_blink_team_white_ch3(void)

{
  ushort color_word_hi_saved;
  ushort color_word_masked;
  int robot_color;
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[271];
#define color_word (*( undefined4 * )( __frame + 0 ))
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    robot_color = sysparam_get_robotcolor();
    color_word_hi_saved = color_word._2_2_;
    color_word._2_2_ = color_word._2_2_ & 0xff;
    color_word_masked = color_word._2_2_;
    color_word = (uint)color_word._2_2_;
    if (g_light_color_blink_toggle == '\0') {
      g_light_color_blink_toggle = '\x01';
    }
    else {
      if (robot_color == 2) {
        color_word._2_2_ = CONCAT11(0xff,(char)color_word_hi_saved);
        color_word = (uint)color_word._2_2_;
      }
      else {
        color_word = CONCAT13(0xff,(uint3)color_word_masked);
      }
      g_light_color_blink_toggle = '\0';
    }
    light_manager_send_color_cmd_6(sendcfg_req_buf,color_word);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}



/* ===== UNIT END 00422fb0_FUN_00422fb0 ===== */
/* ===== UNIT BEGIN 0042308c_FUN_0042308c BYTES=1582 SHA256=d29ad8bd17981bab12fb24ea0df639ae7682090d093153c2cd46e9f1567bca95 ===== */
/* 0042308c light_manager_show_lurk_team_ch3 (was FUN_0042308c) */
/* WARNING: Removing unreachable block (ram,0x004230c4) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between lurk color updates */

void light_manager_show_lurk_team_ch3(void) __asm__("FUN_0042308c");
void light_manager_show_lurk_team_ch3(void)

{
  ushort color_word_hi_saved;
  ushort color_word_masked;
  int robot_color;
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[271];
#define color_word (*( undefined4 * )( __frame + 0 ))
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c % k_light_blink_interval != 0) goto LAB_00423138;
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
  robot_color = sysparam_get_robotcolor();
  color_word_hi_saved = color_word._2_2_;
  color_word._2_2_ = color_word._2_2_ & 0xff;
  color_word_masked = color_word._2_2_;
  color_word = (uint)color_word._2_2_;
  if (lurk_state == '\x02') {
    if (robot_color == 2) {
LAB_00423110:
      color_word = CONCAT13(0xff,(uint3)color_word_masked);
    }
    else {
LAB_00423128:
      color_word._2_2_ = CONCAT11(0xff,(char)color_word_hi_saved);
      color_word = (uint)color_word._2_2_;
    }
  }
  else if (lurk_state == '\0') {
    if (robot_color == 2) goto LAB_00423128;
    goto LAB_00423110;
  }
  light_manager_send_color_cmd_6(sendcfg_req_buf,color_word);
LAB_00423138:
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}



/* ===== UNIT END 0042308c_FUN_0042308c ===== */
/* ===== UNIT BEGIN 00423164_FUN_00423164 BYTES=826 SHA256=3aa711ae6d355635f5355bf2f4770a7ae97349e9a362ace1c1e4a46165b62481 ===== */
/* 00423164 light_manager_blink_purple_robot_ch3 (was FUN_00423164) */
/* file-local robot type constant */
#define k_robot_type_purple 0x80 /* robot type rendered with the purple blink effect */

void light_manager_blink_purple_robot_ch3(void) __asm__("FUN_00423164");
void light_manager_blink_purple_robot_ch3(void)

{
  int robot_type;
  undefined1 sendcfg_req_buf [24];
  
  robot_type = sysparam_get_robottype();
  if (robot_type == k_robot_type_purple) {
    protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
    if (g_light_fx_tick_c < 3) {
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,LIGHT_PURPLE,1);
    }
    g_light_fx_tick_c = g_light_fx_tick_c + 1;
    if (g_light_fx_tick_c == 0xffffffff) {
      g_light_fx_tick_c = 1;
    }
  }
  else {
    light_manager_show_lurk_team_ch3();
  }
  return;
}



/* ===== UNIT END 00423164_FUN_00423164 ===== */
/* ===== UNIT BEGIN 004231f4_FUN_004231f4 BYTES=2866 SHA256=457ed3c8f79e2bb8425c94330c66a5ec4895a99ce1ab396ffd6fd47e6dda6425 ===== */
/* 004231f4 light_manager_decay_heat_glow_ch4 (was FUN_004231f4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* file-local robot type constant */
#define k_robot_type_speed_mon 5 /* robot type that gets the speed-monitor color variant */

void light_manager_decay_heat_glow_ch4(void) __asm__("FUN_004231f4");
void light_manager_decay_heat_glow_ch4(void)

{
  int color_variant;
  undefined4 color_word;
  undefined1 sendcfg_req_buf [28];
  
  color_variant = sysparam_get_robottype();
  color_variant = (uint)(color_variant == k_robot_type_speed_mon) << 1;
  if (g_light_fx_tick_d < 2) {
    if ((g_light_shooter_fx_mask & 2) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_team_color,1);
    }
    if ((g_light_shooter_fx_mask & 8) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
      color_word = g_light_team_color;
LAB_004232a0:
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    }
  }
  else {
    if (3 < g_light_fx_tick_d) {
      if (g_light_fx_tick_d < 6) {
        if ((g_light_shooter_fx_mask & 2) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffd;
          stimer_stop(g_light_shooter_timer_0);
        }
        if ((g_light_shooter_fx_mask & 8) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfff7;
          stimer_stop(g_light_shooter_timer_1);
        }
        if ((g_light_shooter_fx_mask & 0x20) != 0) {
          protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
          light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,color_variant);
          g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
          stimer_stop(g_light_shooter_timer_2);
        }
      }
      goto LAB_0042347c;
    }
    if ((g_light_shooter_fx_mask & 2) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
      light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,1);
    }
    if ((g_light_shooter_fx_mask & 8) != 0) {
      protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
      color_word = g_light_active_color;
      goto LAB_004232a0;
    }
  }
  if ((g_light_shooter_fx_mask & 0x20) != 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_team_color,1);
  }
LAB_0042347c:
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 004231f4_FUN_004231f4 ===== */
/* ===== UNIT BEGIN 004234b4_FUN_004234b4 BYTES=1633 SHA256=21a941a5c6aa040ff336315d203149c50761a1be4ecb24bb3729d34ce3776384 ===== */
/* 004234b4 light_manager_show_steady_team_ch4 (was FUN_004234b4) */
/* WARNING: Removing unreachable block (ram,0x004234d4) */

/* file-local light constants */
#define k_light_blink_interval 10 /* effect ticks between steady color updates */
#define k_robot_type_speed_mon 5 /* robot type using the external speed monitor */

void light_manager_show_steady_team_ch4(void) __asm__("FUN_004234b4");
void light_manager_show_steady_team_ch4(void)

{
  int call_rv;
  undefined1 sendcfg_req_buf [24];
  
  if (g_light_fx_tick_d % k_light_blink_interval != 0) goto LAB_004235b8;
  call_rv = sysparam_get_robottype();
  if (call_rv == k_robot_type_speed_mon) {
    call_rv = RobotState_GetWorkMode();
    if ((call_rv == 2) || (g_light_module_color_variant != '\x02')) {
LAB_0042353c:
      g_light_module_color_variant = '\x02';
    }
    else {
      g_light_module_color_variant = '\0';
    }
  }
  else {
    call_rv = get_ext_speed_mon_en();
    if (call_rv != 0) goto LAB_0042353c;
    g_light_module_color_variant = '\0';
  }
  protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
  protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
  protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,g_light_module_color_variant);
LAB_004235b8:
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}



/* ===== UNIT END 004234b4_FUN_004234b4 ===== */
/* ===== UNIT BEGIN 004235ec_FUN_004235ec BYTES=2038 SHA256=918786cc73e914acea878dbfa2db207bd3960776a1a17af424cb70cb10cf1779 ===== */
/* 004235ec light_manager_send_blink_cmd_0x1158 (was FUN_004235ec) */
/* file-local light-blink constants */
#define k_light_pkt_header 0xfe /* first payload byte of the light commands */
#define k_light_blink_duty 0x32 /* on/off duty constant in the blink payload */
#define k_light_blink_payload_len 0x12 /* blink command payload bytes */
#define k_cmd_light_blink_0x1158 0x1158 /* blink command id */

void light_manager_send_blink_cmd_0x1158(undefined1 channel,uint color_a,uint color_b,uint blink_period) __asm__("FUN_004235ec");
void light_manager_send_blink_cmd_0x1158(undefined1 channel,uint color_a,uint color_b,uint blink_period)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[65302];
#define blink_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define blink_pkt_channel (*( undefined1 * )( __frame + 1 ))
#define blink_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define blink_pkt_b3 (*( undefined1 * )( __frame + 3 ))
#define blink_pkt_b4 (*( undefined1 * )( __frame + 4 ))
#define blink_pkt_b5 (*( undefined1 * )( __frame + 5 ))
#define blink_pkt_color_a_be (*( uint * )( __frame + 6 ))
#define blink_pkt_color_b_be (*( uint * )( __frame + 10 ))
#define blink_pkt_period_be (*( uint * )( __frame + 14 ))

  blink_pkt_b0 = k_light_pkt_header;
  blink_pkt_b2 = 1;
  blink_pkt_b3 = 1;
  blink_pkt_b4 = k_light_blink_duty;
  blink_pkt_b5 = 0xff;
  blink_pkt_color_a_be = blink_period << 0x18 | blink_period >> 0x18 | (blink_period & 0xff0000) >> 8 | (blink_period & 0xff00) << 8
  ;
  blink_pkt_color_b_be = (color_a >> 0x10 & 0xff) << 8 | (color_a >> 0x18) << 0x10 | (color_a >> 8) << 0x18;
  blink_pkt_period_be = (color_b >> 0x10 & 0xff) << 8 | (color_b >> 0x18) << 0x10 | (color_b >> 8) << 0x18;
  blink_pkt_channel = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_blink_0x1158,&blink_pkt_b0,k_light_blink_payload_len);
  return;
}



/* ===== UNIT END 004235ec_FUN_004235ec ===== */
/* ===== UNIT BEGIN 00423730_FUN_00423730 BYTES=630 SHA256=44325a8a9452fce1974dcd2ecbe43ecf77d7a9f93aba8a8e39187a8ca2883567 ===== */
/* 00423730 light_manager_blink_find_robot_ch0 (was FUN_00423730) */
void light_manager_blink_find_robot_ch0(void) __asm__("FUN_00423730");
void light_manager_blink_find_robot_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_004237a0;
  light_manager_send_blink_cmd_0x1158(1,LIGHT_GREEN,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_004237a0:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00423730_FUN_00423730 ===== */
/* ===== UNIT BEGIN 004237cc_FUN_004237cc BYTES=612 SHA256=0b7600124bd1610eee393a21bec66bbd4ea5ac0ff072d2d45218a047ffd18bc1 ===== */
/* 004237cc light_manager_blink_find_robot_ch1 (was FUN_004237cc) */
void light_manager_blink_find_robot_ch1(void) __asm__("FUN_004237cc");
void light_manager_blink_find_robot_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_0042383c;
  light_manager_send_blink_cmd_0x1158(2,LIGHT_GREEN,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_0042383c:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 004237cc_FUN_004237cc ===== */
/* ===== UNIT BEGIN 00423868_FUN_00423868 BYTES=624 SHA256=ea427f6d65dcb3f67173bb1c5327e49b09eb7d4e11293e090e281564fefabdc7 ===== */
/* 00423868 light_manager_blink_kick_out_ch0 (was FUN_00423868) */
void light_manager_blink_kick_out_ch0(void) __asm__("FUN_00423868");
void light_manager_blink_kick_out_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_004238d8;
  light_manager_send_blink_cmd_0x1158(1,LIGHT_WHITE,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_004238d8:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00423868_FUN_00423868 ===== */
/* ===== UNIT BEGIN 00423904_FUN_00423904 BYTES=1301 SHA256=e212225cf92867c74f025984a4cdbfb1ba8bdcdc5e85f2abe4e9c0870f8f746d ===== */
/* 00423904 light_manager_send_solid_cmd_0x1154 (was FUN_00423904) */
/* file-local light-solid constants */
#define k_light_pkt_header 0xfe /* first payload byte of the light commands */
#define k_light_solid_payload_len 7 /* solid-color command payload bytes */
#define k_cmd_light_solid_0x1154 0x1154 /* solid-color command id */

void light_manager_send_solid_cmd_0x1154(undefined1 channel,uint color_word) __asm__("FUN_00423904");
void light_manager_send_solid_cmd_0x1154(undefined1 channel,uint color_word)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[4452];
#define solid_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define solid_pkt_channel (*( undefined1 * )( __frame + 1 ))
#define solid_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define solid_pkt_color_be (*( uint * )( __frame + 3 ))

  solid_pkt_b0 = k_light_pkt_header;
  solid_pkt_b2 = 1;
  solid_pkt_color_be = (color_word & 0xff0000) >> 8 | (color_word >> 0x18) << 0x10 | (color_word >> 8) << 0x18;
  solid_pkt_channel = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_solid_0x1154,&solid_pkt_b0,k_light_solid_payload_len);
  return;
}



/* ===== UNIT END 00423904_FUN_00423904 ===== */
/* ===== UNIT BEGIN 004239c4_FUN_004239c4 BYTES=2736 SHA256=fa200f877c62748f95ad525229fbe39423821d124fb8ea04981c70191b3afe10 ===== */
/* 004239c4 light_manager_show_revive_progress_ch1 (was FUN_004239c4) */
/* file-local revive-effect constants */
#define k_light_revive_brightness 0x4b /* brightness byte in the revive payload */
#define k_light_revive_payload_len 0x13 /* revive command payload bytes */
#define k_cmd_light_revive_0x1160 0x1160 /* revive-progress command id */

void light_manager_show_revive_progress_ch1(void) __asm__("FUN_004239c4");
void light_manager_show_revive_progress_ch1(void)

{
  uint state_val;
  int progress;
  uint cached_val;
  undefined1 sendcfg_req_buf [24];
  undefined1 revive_pkt;
  unsigned char __pad16[16]; unsigned char __frame[281];
#define revive_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define revive_pkt_b1 (*( undefined1 * )( __frame + 1 ))
#define revive_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define revive_pkt_b3 (*( undefined1 * )( __frame + 3 ))
#define revive_pkt_b4 (*( undefined1 * )( __frame + 4 ))
#define revive_pkt_b5 (*( undefined1 * )( __frame + 5 ))
#define revive_pkt_w6 (*( undefined4 * )( __frame + 6 ))
#define revive_pkt_color_be (*( uint * )( __frame + 10 ))
#define revive_pkt_w14 (*( undefined4 * )( __frame + 14 ))

  if (((g_light_fx_tick_a < 3) ||
      (cached_val = (uint)g_light_game_level, state_val = GameState_GetLevel(), cached_val != state_val)) ||
     (cached_val = (uint)g_light_game_progress, state_val = GameState_GetProgress(), cached_val != state_val)) {
    g_light_game_level = GameState_GetLevel();
    g_light_game_progress = GameState_GetProgress();
    if ((g_light_game_level == 0) || (progress = GameState_GetProgress(), progress != 5)) {
      light_manager_send_reset_cmd_0x1162(2);
      light_manager_send_solid_cmd_0x1154(2,g_light_active_color);
    }
    else {
      light_manager_send_reset_cmd_0x1162(2);
      light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8)
      ;
      revive_pkt_b1 = GameState_GetLevel();
      revive_pkt_b0 = 2;
      revive_pkt_b2 = 1;
      revive_pkt_b3 = 1;
      revive_pkt_b4 = k_light_revive_brightness;
      revive_pkt_b5 = 0;
      revive_pkt_w6 = 0xdc000000;
      revive_pkt_color_be = (g_light_active_color >> 0x10 & 0xff) << 8 | (g_light_active_color >> 0x18) << 0x10 |
                 (g_light_active_color >> 8) << 0x18;
      revive_pkt_w14 = 0;
      protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
      protocol_sendcfg_version(sendcfg_req_buf,1);
      protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
      protocol_send(sendcfg_req_buf,k_cmd_light_revive_0x1160,&revive_pkt,k_light_revive_payload_len);
    }
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 004239c4_FUN_004239c4 ===== */
/* ===== UNIT BEGIN 00423bc0_FUN_00423bc0 BYTES=706 SHA256=633113879efdb893bb954b78e90d65029cb5a4464455b1f44d6d69c79663dfbe ===== */
/* 00423bc0 light_manager_blink_yellow_ch1 (was FUN_00423bc0) */
void light_manager_blink_yellow_ch1(void) __asm__("FUN_00423bc0");
void light_manager_blink_yellow_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
    light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (g_light_fx_tick_a < 3) {
    light_manager_send_blink_cmd_0x1158(2,LIGHT_YELLOW,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500)
    ;
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00423bc0_FUN_00423bc0 ===== */
/* ===== UNIT BEGIN 00423c88_FUN_00423c88 BYTES=702 SHA256=9289c85058c400bd28d422470cc9eeeb39f147702b7b14eb479012260bee3c55 ===== */
/* 00423c88 light_manager_blink_white_ch1 (was FUN_00423c88) */
void light_manager_blink_white_ch1(void) __asm__("FUN_00423c88");
void light_manager_blink_white_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
    light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (g_light_fx_tick_a < 3) {
    light_manager_send_blink_cmd_0x1158(2,LIGHT_WHITE,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,200)
    ;
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00423c88_FUN_00423c88 ===== */
/* ===== UNIT BEGIN 00423d50_FUN_00423d50 BYTES=16428 SHA256=e9f4b867f50f08a911a2af7948038565c5fef8868d64bd06ca130c8eaef7ea79 ===== */
#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 00423d50 light_manager_thread_main (was FUN_00423d50) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* file-local light-manager constants */
#define k_light_mode_entry_stride 0x14 /* bytes per light mode table row */
#define k_light_mode_table_bytes 0x244 /* copied light mode handler table bytes */
#define k_light_mode_handler_count 0x1d /* mode handler entries scanned per row */
#define k_light_fx_state_table_size 0x50 /* g_light_fx_state_table clear size */
#define k_light_thread_period_ms 0x32 /* light-manager thread period (50 ms) */
#define k_stimer_period_infinite 0xffffffff /* stimer "no timeout" period */
#define k_hp_percent_full 100 /* HP is reported as a 0..100 percentage */

void light_manager_thread_main(void) __asm__("FUN_00423d50");
void light_manager_thread_main(void)

{
  int table_offset;
  uint3 active_color_tmp;
  int phase_state;
  undefined **p_mode_tbl_end;
  undefined4 heat_threshold;
  uint effect_mask_acc;
  int table_step;
  undefined4 *p_fx_state;
  uint server_light_bits;
  undefined4 scratch_u32;
  undefined *p_handler_fn;
  undefined *p_handler_arg;
  uint module_work;
  undefined *p_handler_arg_end;
  int call_rv;
  int tbl_byte_offset;
  uint light_bits_work;
  int_u *p_fx_state_entry;
  char *p_pending_flag;
  uint mask_work;
  undefined **p_handler_tbl;
  char offline_count;
  undefined8 vital_mask64;
  unsigned char __pad16[16]; unsigned char __frame[2090];
#define fault_inuse_buf (*( char (*)[16] )( __frame + 0 ))
#define real_offline_lo (*( uint * )( __frame + 24 ))
#define real_offline_hi (*( uint * )( __frame + 28 ))
#define real_offline_buf (*( char (*)[8] )( __frame + 32 ))
#define fault_inuse_lo (*( uint * )( __frame + 40 ))
#define fault_inuse_hi (*( uint * )( __frame + 44 ))
#define module_index (*( uint * )( __frame + 56 ))
#define offline_mask_lo (*( uint * )( __frame + 60 ))
  undefined1 fault_inuse_buf2 [8];

  undefined1 time_base [8];

  g_light_shooter_timer_0 = stimer_creat("shooter_timer[0]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer0_cb);
  g_light_shooter_timer_1 = stimer_creat("shooter_timer[1]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer1_cb);
  g_light_shooter_timer_2 = stimer_creat("shooter_timer[2]",k_stimer_period_infinite,0,0,light_manager_shooter_heat_timer2_cb);
  event_subscriber_init(&g_light_event_subscriber,0);
  event_subscribe(&g_light_event_subscriber,0x1200,0x26,2,light_manager_shooter_speed_heat_cb);
  event_subscribe(&g_light_event_subscriber,0x1502,0x12,2,light_manager_forward_cmd_0x1502_cb);
  phase_state = 0;
  call_rv = 0;
  do {
    table_step = 0;
    do {
      tbl_byte_offset = table_step * 2;
      table_offset = table_step + phase_state;
      table_step = table_step + 4;
      *(undefined4 *)((int)&g_light_fx_config_table + table_offset) =
           *(undefined4 *)((int)&g_light_mode_handler_args + call_rv + tbl_byte_offset);
    } while (table_step != k_light_mode_entry_stride);
    phase_state = phase_state + k_light_mode_entry_stride;
    call_rv = phase_state * 2;
  } while (phase_state != k_light_mode_table_bytes);
  RobotState_ModuleOnlineDec(0);
  RobotState_ModuleOnlineDec(1);
  RobotState_ModuleOnlineDec(2);
  RobotState_ModuleOnlineDec(3);
  RobotState_ModuleOnlineDec(4);
  RobotState_ModuleOnlineDec(5);
  RobotState_ModuleOnlineDec(6);
  RobotState_ModuleOnlineDec(7);
  RobotState_ModuleOnlineDec(8);
  RobotState_ModuleOnlineDec(9);
  RobotState_ModuleOnlineDec(10);
  RobotState_ModuleOnlineDec(0xb);
  RobotState_ModuleOnlineDec(0xc);
  RobotState_ModuleOnlineDec(0xe);
  memset(&g_light_fx_state_table,0,k_light_fx_state_table_size);
  g_light_event_pending_word0 = 0;
  g_light_event_pending_word2 = 0;
  g_light_event_pending_word4 = 0;
  p_fx_state = &g_light_fx_state_table;
  p_handler_tbl = &p_light_mode_handler_table;
  do {
    p_mode_tbl_end = p_handler_tbl + 2;
    *p_fx_state = *p_handler_tbl;
    p_handler_arg = p_handler_tbl[1];
    p_fx_state[2] = 0;
    p_fx_state[1] = p_handler_arg;
    p_fx_state = p_fx_state + 4;
    p_handler_tbl = p_mode_tbl_end;
  } while (p_mode_tbl_end != &p_light_mode_handler_table_group1);
  phase_state = sysparam_get_robotcolor();
  g_light_robot_color = (undefined1)phase_state;
  if (phase_state == 2) {
    g_light_active_color._2_2_ = CONCAT11(100,(char)g_light_active_color);
    g_light_active_color = (uint)g_light_active_color._2_2_;
    g_light_enemy_color_b = 100;
    g_light_enemy_color = 0;
    g_light_team_color_b0 = 100;
    g_light_team_color_b2 = 0;
  }
  else {
    g_light_active_color._1_3_ = g_light_active_color._1_3_ & 0xffff;
    active_color_tmp = g_light_active_color._1_3_;
    g_light_active_color = CONCAT13(100,g_light_active_color._1_3_);
    g_light_active_color._2_2_ = (ushort)(byte)active_color_tmp;
    g_light_enemy_color_b = 0;
    g_light_enemy_color = g_light_active_color._0_2_;
    g_light_team_color_b0 = 0;
    g_light_team_color_b2 = 100;
  }
  g_light_team_color_b1 = 0;
  phase_state = 2;
  get_systemtime(1,time_base);
  do {
    p_pending_flag = &g_light_event_pending_0;
    light_bits_work = 0;
    event_msg_process(&g_light_event_subscriber);
    do {
      if (*p_pending_flag != '\0') {
        (&g_light_fx_state_param)[light_bits_work * 0x10] = p_pending_flag[1];
        server_light_bits = light_bits_work & 0xff;
        *p_pending_flag = '\0';
        if (server_light_bits == 2) {
          if (g_light_event_pending_word2._1_1_ != '\0') {
            g_light_fx_tick_b = 0;
          }
        }
        else if (server_light_bits < 3) {
          if (server_light_bits == 1) {
            if (g_light_event_pending_3 != '\0') {
              g_light_fx_tick_a = 0;
              light_manager_send_reset_cmd_0x1162(2);
              scratch_u32 = 2;
              goto LAB_004240b4;
            }
          }
          else {
LAB_00424078:
            if (g_light_event_pending_1 != '\0') {
              g_light_fx_tick_main = 0;
              light_manager_send_reset_cmd_0x1162(1);
              scratch_u32 = 1;
LAB_004240b4:
              light_manager_send_solid_cmd_0x1154(scratch_u32,g_light_active_color);
            }
          }
        }
        else if (server_light_bits == 3) {
          if ((char)g_light_event_pending_word2 != '\0') {
            g_light_fx_tick_c = 0;
          }
        }
        else {
          if (server_light_bits != 4) goto LAB_00424078;
          if ((char)g_light_event_pending_word4 != '\0') {
            g_light_fx_tick_d = 0;
          }
        }
      }
      light_bits_work = light_bits_work + 1;
      p_pending_flag = p_pending_flag + 2;
    } while (light_bits_work != 5);
    light_bits_work = GameState_GetLightEffect();
    server_light_bits = GameState_GetServerLightEffect();
    scratch_u32 = GameState_GetShootHeat(0);
    heat_threshold = GameState_GetShootHeatThreshold(0);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_00424188:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffe;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(0);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_00424188;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 1;
    }
    scratch_u32 = GameState_GetShootHeat(1);
    heat_threshold = GameState_GetShootHeatThreshold(1);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_004241e8:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffb;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(1);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_004241e8;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 4;
    }
    scratch_u32 = GameState_GetShootHeat(2);
    heat_threshold = GameState_GetShootHeatThreshold(2);
    call_rv = __gtsf2(scratch_u32,heat_threshold);
    if (call_rv < 1) {
LAB_00424248:
      g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffef;
    }
    else {
      scratch_u32 = GameState_GetShootHeatThreshold(2);
      call_rv = __gtsf2(scratch_u32,0);
      if (call_rv < 1) goto LAB_00424248;
      g_light_shooter_fx_mask = g_light_shooter_fx_mask | 0x10;
    }
    RobotState_ModuleGetRealOffline(real_offline_buf);
    module_state_errno_fault_inuse_get(fault_inuse_buf);
    offline_count = fault_inuse_buf[0];
    module_state_errno_fault_inuse_get(fault_inuse_buf2);
    module_work = 1;
    offline_mask_lo = real_offline_lo;
    mask_work = real_offline_hi;
    if ((real_offline_hi & 0x7fe) != 0) {
      do {
        module_index = module_work;
        module_work = module_state_errno_get(module_work);
        if ((0x52 < module_work) && (call_rv = module_state_errno_get(module_index), call_rv != 0xff)) {
          module_work = ~(1 << (module_index & 0x1f));
          offline_count = offline_count + -1;
          offline_mask_lo = offline_mask_lo & (int)module_work >> 0x1f;
          mask_work = mask_work & module_work;
        }
        module_work = module_index + 1;
      } while (module_work != 0xb);
    }
    offline_mask_lo = fault_inuse_lo | offline_mask_lo;
    mask_work = fault_inuse_hi | mask_work;
    vital_mask64 = RobotCfgTab_GetVitalModuleMask();
    mask_work = mask_work & (uint)vital_mask64;
    offline_mask_lo = offline_mask_lo & (uint)((ulonglong)vital_mask64 >> 0x20);
    call_rv = RobotState_GetWorkMode();
    module_work = offline_mask_lo;
    if (call_rv == 0) {
      effect_mask_acc = g_light_effect_mask | 2;
    }
    else {
      effect_mask_acc = g_light_effect_mask & 0xfffffffd;
    }
    if ((server_light_bits & 8) == 0) {
      effect_mask_acc = effect_mask_acc & 0xfffffffb;
    }
    else {
      effect_mask_acc = effect_mask_acc | 4;
    }
    if ((server_light_bits & 0x400) == 0) {
      effect_mask_acc = effect_mask_acc & 0xfffffff7;
    }
    else {
      effect_mask_acc = effect_mask_acc | 8;
    }
    if ((g_light_shooter_fx_mask & 0x15) == 0) {
      effect_mask_acc = effect_mask_acc & 0xffffffef;
    }
    else {
      effect_mask_acc = effect_mask_acc | 0x10;
    }
    if ((g_light_shooter_fx_mask & 0x2a) == 0) {
      g_light_effect_mask = effect_mask_acc & 0xffffffdf;
    }
    else {
      g_light_effect_mask = effect_mask_acc | 0x20;
    }
    if ((offline_mask_lo == 0 && mask_work == 0) || (call_rv = GameState_GetProgress(), call_rv == 5)) {
      g_light_effect_mask = g_light_effect_mask & 0xffffffbf;
      if ((module_work != 0 || mask_work != 0) ||
         ((offline_count == '\0' && real_offline_buf[0] == '\0' || (call_rv = GameState_GetProgress(), call_rv == 5))
         )) goto LAB_0042446c;
      g_light_effect_mask = g_light_effect_mask | 0x80;
LAB_00424480:
      if ((offline_count == '\0' && real_offline_buf[0] == '\0') || (call_rv = GameState_GetProgress(), call_rv != 5)
         ) goto LAB_004244bc;
      g_light_effect_mask = g_light_effect_mask | 0x100;
LAB_004244f0:
      mask_work = g_light_effect_mask & 0xfffffdff;
    }
    else {
      g_light_effect_mask = g_light_effect_mask | 0x40;
LAB_0042446c:
      g_light_effect_mask = g_light_effect_mask & 0xffffff7f;
      if (module_work == 0 && mask_work == 0) goto LAB_00424480;
LAB_004244bc:
      g_light_effect_mask = g_light_effect_mask & 0xfffffeff;
      if ((module_work == 0 && mask_work == 0) || (call_rv = GameState_GetProgress(), call_rv != 5))
      goto LAB_004244f0;
      mask_work = g_light_effect_mask | 0x200;
    }
    if ((server_light_bits & 6) == 0) {
      mask_work = mask_work & 0xfffffbff;
    }
    else {
      mask_work = mask_work | 0x400;
    }
    if ((server_light_bits & 1) == 0) {
      mask_work = mask_work & 0xfffff7ff;
    }
    else {
      mask_work = mask_work | 0x800;
    }
    if ((server_light_bits & 0x80) == 0) {
      mask_work = mask_work & 0xffffefff;
    }
    else {
      mask_work = mask_work | 0x1000;
    }
    if ((server_light_bits & 3) == 3) {
      g_light_effect_mask = mask_work | 0x2000;
    }
    else {
      g_light_effect_mask = mask_work & 0xffffdfff;
    }
    call_rv = RobotState_GetWorkMode();
    if (call_rv != 0) {
      if ((light_bits_work & 0x200000) == 0) {
        g_light_effect_mask = g_light_effect_mask & 0xffffbfff;
      }
      else {
        g_light_effect_mask = g_light_effect_mask | 0x4000;
        call_rv = GameState_GetCurHP();
        if (0 < call_rv) {
          g_light_white_effect_timer = k_stimer_period_infinite;
        }
      }
      if ((light_bits_work & 0x100000) == 0) {
        g_light_effect_mask = g_light_effect_mask & 0xffff7fff;
      }
      else {
        g_light_effect_mask = g_light_effect_mask | 0x8000;
      }
    }
    if ((server_light_bits & 0x40) != 0) {
      g_light_effect_mask = g_light_effect_mask | 0x10000;
    }
    mask_work = k_hp_percent_full; /* 100% */
    call_rv = GameState_GetMaxHP();
    if (0 < call_rv) {
      call_rv = GameState_GetCurHP();
      table_step = GameState_GetMaxHP();
      if (table_step == 0) {
        trap(0x1c00);
      }
      mask_work = (call_rv * k_hp_percent_full) / table_step & 0xff;
    }
    call_rv = GameState_GetProgress();
    if (((call_rv == 6) || (99 < g_light_revive_progress)) || (0x13 < mask_work)) {
      GameState_ClearLightEffectBits(0x1000000);
    }
    if ((light_bits_work & 0x1000000) == 0) {
      g_light_effect_mask = g_light_effect_mask & 0xfffdffff;
    }
    else {
      g_light_effect_mask = g_light_effect_mask | 0x20000;
    }
    call_rv = GameState_GetCurHP();
    if (call_rv == 0) {
      mask_work = g_light_effect_mask | 0x40000;
    }
    else {
      mask_work = g_light_effect_mask & 0xfffbffff;
    }
    if ((server_light_bits & 0x20) == 0) {
      mask_work = mask_work & 0xfff7ffff;
    }
    else {
      mask_work = mask_work | 0x80000;
    }
    if ((server_light_bits & 0x100) == 0) {
      mask_work = mask_work & 0xffefffff;
    }
    else {
      mask_work = mask_work | 0x100000;
    }
    if ((light_bits_work & 0x400000) == 0) {
      mask_work = mask_work & 0xffbfffff;
    }
    else {
      mask_work = mask_work | 0x400000;
    }
    if ((light_bits_work & 0x2000000) == 0) {
      g_light_effect_mask = mask_work & 0xfbffffff;
    }
    else {
      g_light_effect_mask = mask_work | 0x4000000;
    }
    if (((server_light_bits & 0x800) == 0) ||
       ((call_rv = sysparam_get_robottype(), call_rv != 0x80 &&
        (call_rv = sysparam_get_robottype(), call_rv != 4)))) {
      light_bits_work = g_light_effect_mask & 0xf7ffffff;
    }
    else {
      light_bits_work = g_light_effect_mask | 0x8000000;
    }
    if (lurk_state == '\x01') {
      g_light_effect_mask = light_bits_work | 0x10000000;
    }
    else {
      g_light_effect_mask = light_bits_work & 0xefffffff;
    }
    if (phase_state == 1) {
      p_fx_state_entry = &g_light_fx_state_table;
      p_handler_tbl = &p_light_mode_handler_table;
      do {
        if (*(char *)(p_fx_state_entry + 3) != '\0') {
          p_handler_fn = *p_handler_tbl;
          p_handler_arg = p_handler_tbl[1];
          phase_state = 0;
          light_bits_work = 0;
          do {
            p_handler_arg_end = (undefined *)((int_u *)((int)p_handler_tbl + phase_state))[1];
            if ((p_handler_arg < p_handler_arg_end) && ((1 << (light_bits_work & 0x1f) & g_light_effect_mask) != 0)) {
              p_handler_fn = *(undefined **)((int)p_handler_tbl + phase_state);
              p_handler_arg = p_handler_arg_end;
            }
            light_bits_work = light_bits_work + 1;
            phase_state = phase_state + 0x28;
          } while (light_bits_work != k_light_mode_handler_count);
          if (p_handler_arg != (undefined *)p_fx_state_entry[1]) {
            if ((undefined *)*p_fx_state_entry != p_handler_fn) {
              p_fx_state_entry[2] = 0;
            }
            *p_fx_state_entry = (int)p_handler_fn;
            p_fx_state_entry[1] = (int)p_handler_arg;
          }
          if (CBK(*p_fx_state_entry)) {
            (*(code *)*p_fx_state_entry)();
          }
        }
        p_fx_state_entry = p_fx_state_entry + 4;
        p_handler_tbl = p_handler_tbl + 2;
      } while ((ushort *)p_fx_state_entry != &g_light_shooter_fx_mask);
      phase_state = 2;
    }
    else {
      phase_state = 1;
    }
    sleepms_until(1,time_base,k_light_thread_period_ms);
  } while( true );
}



/* ===== UNIT END 00423d50_FUN_00423d50 ===== */
/* ===== UNIT BEGIN 004249b8_FUN_004249b8 BYTES=520 SHA256=a95c2cd2b19db847d0254ff6d477fada648c06b700f29b3dd340adab137259a8 ===== */
/* 004249b8 light_manager_flash_yellow_ch0 (was FUN_004249b8) */
void light_manager_flash_yellow_ch0(void) __asm__("FUN_004249b8");
void light_manager_flash_yellow_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_00424a00;
  light_manager_send_solid_cmd_0x1154(1,LIGHT_YELLOW);
LAB_00424a00:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 004249b8_FUN_004249b8 ===== */
/* ===== UNIT BEGIN 00424a2c_FUN_00424a2c BYTES=502 SHA256=3b83a490457f7517f025fbeb32634155c9e0c84f494d08589af7aeba09e5a445 ===== */
/* 00424a2c light_manager_flash_yellow_ch1 (was FUN_00424a2c) */
void light_manager_flash_yellow_ch1(void) __asm__("FUN_00424a2c");
void light_manager_flash_yellow_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424a74;
  light_manager_send_solid_cmd_0x1154(2,LIGHT_YELLOW);
LAB_00424a74:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424a2c_FUN_00424a2c ===== */
/* ===== UNIT BEGIN 00424aa0_FUN_00424aa0 BYTES=442 SHA256=8220ed704230678e1508d94bc357040fc6545109afac97c419ff301d5bb7014e ===== */
/* 00424aa0 light_manager_set_green_ch0 (was FUN_00424aa0) */
void light_manager_set_green_ch0(void) __asm__("FUN_00424aa0");
void light_manager_set_green_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_GREEN);
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424aa0_FUN_00424aa0 ===== */
/* ===== UNIT BEGIN 00424b04_FUN_00424b04 BYTES=498 SHA256=1f86c7646dbc113fca1369a4dd87456e9f9d9364fd4c55aef21144c177588ab3 ===== */
/* 00424b04 light_manager_flash_green_ch1 (was FUN_00424b04) */
void light_manager_flash_green_ch1(void) __asm__("FUN_00424b04");
void light_manager_flash_green_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424b4c;
  light_manager_send_solid_cmd_0x1154(2,LIGHT_GREEN);
LAB_00424b4c:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424b04_FUN_00424b04 ===== */
/* ===== UNIT BEGIN 00424b78_FUN_00424b78 BYTES=620 SHA256=8bc0640bb95e7c37ba57fb4c1a31516aa692f5329e93a950861e2e93d87a3203 ===== */
/* 00424b78 light_manager_flash_hit_white_ch0 (was FUN_00424b78) */
void light_manager_flash_hit_white_ch0(void) __asm__("FUN_00424b78");
void light_manager_flash_hit_white_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
  }
  else if (g_light_fx_tick_main < 3) {
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
    g_light_white_effect_timer = g_light_startup_flash_time;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424b78_FUN_00424b78 ===== */
/* ===== UNIT BEGIN 00424c0c_FUN_00424c0c BYTES=510 SHA256=235b3403beedf50a297ba2a02d528e04e9e931757d4980e1b8649cbcec67c241 ===== */
/* 00424c0c light_manager_flash_hit_white_ch1 (was FUN_00424c0c) */
void light_manager_flash_hit_white_ch1(void) __asm__("FUN_00424c0c");
void light_manager_flash_hit_white_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424c54;
  light_manager_send_solid_cmd_0x1154(2,LIGHT_WHITE);
LAB_00424c54:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424c0c_FUN_00424c0c ===== */
/* ===== UNIT BEGIN 00424c80_FUN_00424c80 BYTES=569 SHA256=ba3a4c694d6f807be11d4648119246416d141c0892039abbbfa72bd88b92cca7 ===== */
/* 00424c80 light_manager_flash_timed_white_ch0 (was FUN_00424c80) */
void light_manager_flash_timed_white_ch0(void) __asm__("FUN_00424c80");
void light_manager_flash_timed_white_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
  }
  else if (7 < g_light_fx_tick_main) {
    g_light_effect_mask = g_light_effect_mask & 0xfffeffff;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424c80_FUN_00424c80 ===== */
/* ===== UNIT BEGIN 00424d0c_FUN_00424d0c BYTES=535 SHA256=4b18cf8a4308edbeec9af734f2b4eb6778a3d13c778b50c753dc697321fe1050 ===== */
/* 00424d0c light_manager_flash_timed_white_ch1 (was FUN_00424d0c) */
void light_manager_flash_timed_white_ch1(void) __asm__("FUN_00424d0c");
void light_manager_flash_timed_white_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
    light_manager_send_solid_cmd_0x1154(2,LIGHT_WHITE);
  }
  else if (7 < g_light_fx_tick_a) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424d0c_FUN_00424d0c ===== */
/* ===== UNIT BEGIN 00424d8c_FUN_00424d8c BYTES=504 SHA256=3aab3e296ad06d75fac94f4843c2a6c3305738d90f4ce9fae1a4a8c1b696b9b9 ===== */
/* 00424d8c light_manager_flash_team_ch1 (was FUN_00424d8c) */
void light_manager_flash_team_ch1(void) __asm__("FUN_00424d8c");
void light_manager_flash_team_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424dd4;
  light_manager_send_solid_cmd_0x1154(2,g_light_active_color);
LAB_00424dd4:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424d8c_FUN_00424d8c ===== */
/* ===== UNIT BEGIN 00424e00_FUN_00424e00 BYTES=580 SHA256=a785326c1e457cd505d3e244c2cfa84ed84ccd317537fe4934da2c1acd7553fd ===== */
/* 00424e00 light_manager_flash_dark_ch0 (was FUN_00424e00) */
void light_manager_flash_dark_ch0(void) __asm__("FUN_00424e00");
void light_manager_flash_dark_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_00424e64;
  light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424e64:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424e00_FUN_00424e00 ===== */
/* ===== UNIT BEGIN 00424e90_FUN_00424e90 BYTES=562 SHA256=d4e2b672cfb623c5fa6943ae3841d385d40c48894762399794cfca99dc1b26e8 ===== */
/* 00424e90 light_manager_flash_dark_ch1 (was FUN_00424e90) */
void light_manager_flash_dark_ch1(void) __asm__("FUN_00424e90");
void light_manager_flash_dark_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424ef4;
  light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424ef4:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00424e90_FUN_00424e90 ===== */
/* ===== UNIT BEGIN 00424f20_FUN_00424f20 BYTES=783 SHA256=fae43bf364444277f3f526dab69128c0f335e2dff9d0219465046d2b1cda261b ===== */
/* 00424f20 light_manager_blink_ir_recv_ch0 (was FUN_00424f20) */
/* color_word: active or dark color sent to channel 0 */

void light_manager_blink_ir_recv_ch0(void) __asm__("FUN_00424f20");
void light_manager_blink_ir_recv_ch0(void)

{
  int color_word;
  
  if ((g_light_fx_tick_main & 1) == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    color_word = g_light_active_color;
  }
  else {
    color_word = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
  }
  light_manager_send_solid_cmd_0x1154(1,color_word);
  if (1 < g_light_fx_tick_main) {
    g_light_effect_mask = g_light_effect_mask & 0xfeffffff;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424f20_FUN_00424f20 ===== */
/* ===== UNIT BEGIN 00424fdc_FUN_00424fdc BYTES=442 SHA256=3ae76cdb8ac8a32b49fe069a4e5a669289fea05ee73682dd2b01c359b1c0699b ===== */
/* 00424fdc light_manager_set_white_ch0 (was FUN_00424fdc) */
void light_manager_set_white_ch0(void) __asm__("FUN_00424fdc");
void light_manager_set_white_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00424fdc_FUN_00424fdc ===== */
/* ===== UNIT BEGIN 00425040_FUN_00425040 BYTES=498 SHA256=e623a8ef67ac86a8299a0d7d90bbd3ed084eacf6f95eeb4814836c35689afb76 ===== */
/* 00425040 light_manager_flash_white_ch1 (was FUN_00425040) */
void light_manager_flash_white_ch1(void) __asm__("FUN_00425040");
void light_manager_flash_white_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00425088;
  light_manager_send_solid_cmd_0x1154(2,LIGHT_WHITE);
LAB_00425088:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}



/* ===== UNIT END 00425040_FUN_00425040 ===== */
/* ===== UNIT BEGIN 004250b4_FUN_004250b4 BYTES=1280 SHA256=7bd4b363e03c7b64a45e3720c3b4d7f6b7e5f1feb2b42714abefef8086745f2c ===== */
/* 004250b4 light_manager_send_bar_level_cmd_0x1156 (was FUN_004250b4) */
#define k_light_cmd_bar_level 0x1156
#define k_light_pkt_prefix 0xfe
void light_manager_send_bar_level_cmd_0x1156(uint color,undefined1 bar_level) __asm__("FUN_004250b4");
void light_manager_send_bar_level_cmd_0x1156(uint color,undefined1 bar_level)

{
  /* wave 2: cmd 0x1156 payload image: 0xfe prefix, version, attr, bar level, packed color. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[4454];
#define bar_pkt_prefix (*( undefined1 * )( __frame + 0 ))
#define bar_pkt_version (*( undefined1 * )( __frame + 1 ))
#define bar_pkt_attr (*( undefined1 * )( __frame + 2 ))
#define bar_pkt_level (*( undefined1 * )( __frame + 3 ))
#define bar_pkt_color (*( uint * )( __frame + 4 ))

  bar_pkt_prefix = k_light_pkt_prefix;
  bar_pkt_version = 1;
  bar_pkt_attr = 1;
  bar_pkt_color = (color & 0xff0000) >> 8 | (color >> 0x18) << 0x10 | (color >> 8) << 0x18;
  bar_pkt_level = bar_level;
  protocol_sendcfg_receiver(sendcfg_ctx,5,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_light_cmd_bar_level,&bar_pkt_prefix,8);
  return;
}



/* ===== UNIT END 004250b4_FUN_004250b4 ===== */
/* ===== UNIT BEGIN 00425174_FUN_00425174 BYTES=729 SHA256=e15901553fa72b2af9f096551ff9e080a2716a9f5ec7ccc4355f0833e13f596c ===== */
/* 00425174 light_manager_show_idle_level_ch0 (was FUN_00425174) */
void light_manager_show_idle_level_ch0(void) __asm__("FUN_00425174");
void light_manager_show_idle_level_ch0(void)

{
  /* wave 2: work_mode holds RobotState_GetWorkMode(). */
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 0) {
    if (g_light_fx_tick_main == 0) {
      light_manager_send_reset_cmd_0x1162(1);
    }
    else if (g_light_fx_tick_main < 0x1e) {
      light_manager_send_bar_level_cmd_0x1156(g_light_active_color,(g_light_fx_tick_main & 0x7f) << 1);
    }
    g_light_fx_tick_main = g_light_fx_tick_main + 1;
    if (g_light_fx_tick_main == 0xffffffff) {
      g_light_fx_tick_main = 0x1e;
    }
  }
  return;
}



/* ===== UNIT END 00425174_FUN_00425174 ===== */
/* ===== UNIT BEGIN 004251f4_FUN_004251f4 BYTES=972 SHA256=2e57c3eaec41b631c9463022edf4a25d287edc0641383eed61145838eb1de829 ===== */
/* 004251f4 light_manager_show_hp_bar_ch0 (was FUN_004251f4) */
void light_manager_show_hp_bar_ch0(void) __asm__("FUN_004251f4");
void light_manager_show_hp_bar_ch0(void)

{
  /* wave 2: hp_percent is the HP bar level; hp_value/max_hp are HP fetch scratch. */
  int hp_value;
  int max_hp;
  uint hp_percent;
  
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  hp_percent = 100;
  hp_value = GameState_GetMaxHP();
  if (0 < hp_value) {
    hp_value = GameState_GetCurHP();
    max_hp = GameState_GetMaxHP();
    if (max_hp == 0) {
      trap(0x1c00);
    }
    hp_percent = (hp_value * 100) / max_hp & 0xff;
    if (hp_percent == 0) {
      hp_value = GameState_GetCurHP();
      hp_percent = (uint)(0 < hp_value);
    }
  }
  light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 004251f4_FUN_004251f4 ===== */
/* ===== UNIT BEGIN 004252bc_FUN_004252bc BYTES=981 SHA256=73efeb095319735aa2250318799daf337a949569b2d3efdb75d1d460142043e2 ===== */
/* 004252bc light_manager_show_green_hp_bar_ch0 (was FUN_004252bc) */
void light_manager_show_green_hp_bar_ch0(void) __asm__("FUN_004252bc");
void light_manager_show_green_hp_bar_ch0(void)

{
  /* wave 2: hp_percent is the HP bar level; hp_value/max_hp are HP fetch scratch. */
  int hp_value;
  int max_hp;
  uint hp_percent;
  
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  hp_percent = 100;
  hp_value = GameState_GetMaxHP();
  if (0 < hp_value) {
    hp_value = GameState_GetCurHP();
    max_hp = GameState_GetMaxHP();
    if (max_hp == 0) {
      trap(0x1c00);
    }
    hp_percent = (hp_value * 100) / max_hp & 0xff;
    if (hp_percent == 0) {
      hp_value = GameState_GetCurHP();
      hp_percent = (uint)(0 < hp_value);
    }
  }
  light_manager_send_bar_level_cmd_0x1156(LIGHT_GREEN,hp_percent);
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 004252bc_FUN_004252bc ===== */
/* ===== UNIT BEGIN 00425384_FUN_00425384 BYTES=2114 SHA256=b0856aa711b8341b504a133ddcced79a9932b2c96ce9d6d873cf55fab7421438 ===== */
/* 00425384 light_manager_send_charge_cmd_0x1157 (was FUN_00425384) */
#define k_light_cmd_charge 0x1157
#define k_light_pkt_prefix 0xfe
void light_manager_send_charge_cmd_0x1157(uint color,undefined4 hp_percent,uint charge_duration) __asm__("FUN_00425384");
void light_manager_send_charge_cmd_0x1157(uint color,undefined4 hp_percent,uint charge_duration)

{
  /* wave 2: cmd 0x1157 charge packet image; hp_percent is scaled to 0..30. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined4 scaled_level_f;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65304];
#define charge_pkt_prefix (*( undefined1 * )( __frame + 0 ))
#define charge_pkt_version (*( undefined1 * )( __frame + 1 ))
#define charge_pkt_attr (*( undefined1 * )( __frame + 2 ))
#define charge_pkt_reserved (*( undefined1 * )( __frame + 3 ))
#define charge_pkt_level (*( undefined1 * )( __frame + 4 ))
#define charge_pkt_effect (*( undefined1 * )( __frame + 5 ))
#define charge_pkt_flag_a (*( undefined1 * )( __frame + 6 ))
#define charge_pkt_flag_b (*( undefined1 * )( __frame + 7 ))
#define charge_pkt_duration (*( uint * )( __frame + 8 ))
#define charge_pkt_color (*( uint * )( __frame + 12 ))

  charge_pkt_version = 1;
  charge_pkt_attr = 1;
  charge_pkt_prefix = k_light_pkt_prefix;
  charge_pkt_reserved = 0;
  scaled_level_f = __floatsisf(hp_percent);
  scaled_level_f = __divsf3(scaled_level_f,k_common_percent_scale_100);
  scaled_level_f = __mulsf3(scaled_level_f,k_light_scale_30);
  charge_pkt_level = __fixunssfsi(scaled_level_f);
  charge_pkt_effect = 2;
  charge_pkt_duration = charge_duration << 0x18 | charge_duration >> 0x18 | (charge_duration & 0xff0000) >> 8 | (charge_duration & 0xff00) << 8
  ;
  charge_pkt_color = (color >> 0x10 & 0xff) << 8 | (color >> 0x18) << 0x10 | (color >> 8) << 0x18;
  charge_pkt_flag_a = 1;
  charge_pkt_flag_b = 0;
  protocol_sendcfg_receiver(sendcfg_ctx,5,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_light_cmd_charge,&charge_pkt_prefix,0x10);
  return;
}



/* ===== UNIT END 00425384_FUN_00425384 ===== */
/* ===== UNIT BEGIN 004254e4_FUN_004254e4 BYTES=4205 SHA256=a059665b94fd8db4af02296b5106771ccbe71b99da366abdf5e8e0b8a810b35b ===== */
/* 004254e4 light_manager_show_hp_bar_charge_ch0 (was FUN_004254e4) */
void light_manager_show_hp_bar_charge_ch0(void) __asm__("FUN_004254e4");
void light_manager_show_hp_bar_charge_ch0(void)

{
  /* wave 2: hp_percent drives the HP bar; flash_* track the HP flash deadline math. */
  uint flash_deadline;
  int hp_value;
  int max_hp;
  undefined4 flash_time_f;
  undefined4 flash_span_f;
  uint now_ms;
  uint hp_percent;
  
  hp_value = GameState_GetMaxHP();
  hp_percent = 100;
  if (0 < hp_value) {
    hp_value = GameState_GetCurHP();
    max_hp = GameState_GetMaxHP();
    if (max_hp == 0) {
      trap(0x1c00);
    }
    hp_percent = (hp_value * 100) / max_hp & 0xff;
    if (hp_percent == 0) {
      hp_value = GameState_GetCurHP();
      hp_percent = (uint)(0 < hp_value);
    }
  }
  flash_deadline = g_light_hp_flash_deadline;
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else {
    if (g_light_fx_tick_main < 0x15) goto LAB_00425834;
    if ((hp_percent <= g_light_hp_percent_last) || (g_light_hp_flash_deadline != 0xffffffff)) {
      if ((hp_percent < g_light_hp_percent_last) && (g_light_hp_flash_deadline == 0xffffffff)) {
        light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
        g_light_hp_percent_last = hp_percent;
        flash_time_f = get_systemtime_ms(1);
        flash_time_f = __floatunsisf(flash_time_f);
        flash_span_f = __floatunsisf(g_light_hp_percent_last);
        flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_time_f = __addsf3(flash_time_f,flash_span_f);
        g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
      }
      else if ((((hp_percent <= g_light_hp_percent_last) || (now_ms = get_systemtime_ms(1), flash_deadline <= now_ms)) &&
               (flash_deadline = g_light_hp_flash_deadline, hp_percent < g_light_hp_percent_last)) &&
              (now_ms = get_systemtime_ms(1), now_ms < flash_deadline)) {
        light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
        g_light_hp_percent_last = hp_percent;
        flash_time_f = get_systemtime_ms(1);
        flash_time_f = __floatunsisf(flash_time_f);
        flash_span_f = __floatunsisf(g_light_hp_percent_last);
        flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_time_f = __addsf3(flash_time_f,flash_span_f);
        g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
        light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
      }
    }
    else {
      light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
      g_light_hp_percent_last = hp_percent;
      flash_time_f = get_systemtime_ms(1);
      flash_time_f = __floatunsisf(flash_time_f);
      flash_span_f = __floatunsisf(g_light_hp_percent_last);
      flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
      flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
      flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
      flash_time_f = __addsf3(flash_time_f,flash_span_f);
      g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
    }
    flash_deadline = g_light_hp_flash_deadline;
    hp_value = get_systemtime_ms(1);
    if (flash_deadline < hp_value - 100U) {
      light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
      g_light_hp_flash_deadline = 0xffffffff;
      goto LAB_00425834;
    }
    if ((g_light_hp_percent_last != hp_percent) || (g_light_hp_flash_deadline != 0xffffffff)) {
      g_light_hp_update_debounce = 0;
      goto LAB_00425834;
    }
    g_light_hp_update_debounce = g_light_hp_update_debounce + 1;
    if (g_light_hp_update_debounce < 10) goto LAB_00425834;
  }
  light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
LAB_00425834:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 004254e4_FUN_004254e4 ===== */
/* ===== UNIT BEGIN 00425874_FUN_00425874 BYTES=2854 SHA256=ed3d39da5dccaf93f58d9344bc9fec4da753052b66bb57181db858c1bb61a0db ===== */
/* 00425874 light_manager_show_revive_progress_ch0 (was FUN_00425874) */
void light_manager_show_revive_progress_ch0(void) __asm__("FUN_00425874");
void light_manager_show_revive_progress_ch0(void)

{
  /* wave 2: progress_pct drives the revive bar; flash_* track the flash deadline math. */
  bool anim_was_other;
  uint now_ms;
  undefined4 flash_time_f;
  undefined4 progress_span_f;
  int now_ms_check;
  uint flash_deadline;
  ushort progress_pct;
  
  progress_pct = g_light_revive_progress;
  if (g_light_revive_progress_last != g_light_revive_progress) {
    g_light_shoot_flash_timestamp = get_systemtime_ms(1);
    g_light_revive_progress_last = g_light_revive_progress;
  }
  flash_deadline = g_light_shoot_flash_timestamp + 1000;
  now_ms = get_systemtime_ms(1);
  if (flash_deadline < now_ms) {
    if (g_light_revive_anim_state == '\0') {
      g_light_revive_anim_state = '\x02';
    }
  }
  else {
    anim_was_other = g_light_revive_anim_state != '\x03';
    g_light_revive_anim_state = '\x01';
    if (anim_was_other) {
      g_light_revive_anim_state = '\0';
    }
  }
  if (g_light_revive_anim_state == '\x01') {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
    g_light_revive_anim_state = '\0';
  }
  else {
    progress_pct = progress_pct & 0xff;
    if (g_light_revive_anim_state == '\x02') {
      light_manager_send_reset_cmd_0x1162(1);
      if (0x5f < progress_pct) {
        progress_pct = 0x5f;
      }
      light_manager_send_bar_level_cmd_0x1156(LIGHT_GREEN,progress_pct);
      g_light_revive_anim_state = '\x03';
    }
  }
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (g_light_revive_anim_state != '\x02') {
    if (g_light_shoot_flash_deadline == 0xffffffff) {
      flash_time_f = get_systemtime_ms(1);
      progress_pct = g_light_revive_progress;
      flash_time_f = __floatunsisf(flash_time_f);
      progress_span_f = __floatsisf(progress_pct);
      progress_span_f = __divsf3(progress_span_f,k_common_percent_scale_100);
      progress_span_f = __mulsf3(progress_span_f,k_light_scale_30);
      flash_time_f = __addsf3(flash_time_f,progress_span_f);
      g_light_shoot_flash_deadline = __fixunssfsi(flash_time_f);
      light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,progress_pct & 0xff,1);
    }
    now_ms = g_light_shoot_flash_deadline;
    now_ms_check = get_systemtime_ms(1);
    if (now_ms < now_ms_check - 100U) {
      g_light_shoot_flash_deadline = 0xffffffff;
    }
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}



/* ===== UNIT END 00425874_FUN_00425874 ===== */
/* ===== UNIT BEGIN 00425b0c_light_manager_off BYTES=136 SHA256=3d58e1e203593d2fa1f2636d5fb8f3d8608f501886ca1c9c0937bbfd8efdda43 ===== */
/* 00425b0c light_manager_off */

void light_manager_off(void)

{
  g_light_effect_mask = g_light_effect_mask | 0x800000;
  return;
}



/* ===== UNIT END 00425b0c_light_manager_off ===== */
/* ===== UNIT BEGIN 00425b24_light_manager_on BYTES=136 SHA256=1e878e9f01a9f41317c2a0f521dd05fdb4bb85705452cd1c81dfbedc672dce8e ===== */
/* 00425b24 light_manager_on */

void light_manager_on(void)

{
  g_light_effect_mask = g_light_effect_mask & 0xff7fffff;
  return;
}



/* ===== UNIT END 00425b24_light_manager_on ===== */
/* ===== UNIT BEGIN 00425b40_light_manager_is_off BYTES=117 SHA256=08ca878c2bfbd8c57cd9dbd8c2460b2a8de5a0bcc108bb16bd59710f141b4dfb ===== */
/* 00425b40 light_manager_is_off */

uint light_manager_is_off(void)

{
  return g_light_effect_mask & 0x800000;
}



/* ===== UNIT END 00425b40_light_manager_is_off ===== */
/* ===== UNIT BEGIN 00425b54_light_manager_bullet_test_on BYTES=159 SHA256=b276eefa68239af675c28f68a2b5204e145e02b8294c006f3589db33ffaeb01d ===== */
/* 00425b54 light_manager_bullet_test_on */

void light_manager_bullet_test_on(void)

{
  g_light_effect_mask = g_light_effect_mask | 0x2000000;
  return;
}



/* ===== UNIT END 00425b54_light_manager_bullet_test_on ===== */
/* ===== UNIT BEGIN 00425b6c_light_manager_bullet_test_off BYTES=162 SHA256=2a424b4748ea038f302542664bdb1078229698a81e5c4aebe3d226429bb96304 ===== */
/* 00425b6c light_manager_bullet_test_off */

void light_manager_bullet_test_off(void)

{
  g_light_effect_mask = g_light_effect_mask & 0xfdffffff;
  return;
}



/* ===== UNIT END 00425b6c_light_manager_bullet_test_off ===== */
/* ===== UNIT BEGIN 00425b88_light_manager_bullet_test_is_off BYTES=148 SHA256=98982639f751c0e9703e8d1e54ab55ace94a2738e5eb389811af7de0b7411695 ===== */
/* 00425b88 light_manager_bullet_test_is_off */

uint light_manager_bullet_test_is_off(void)

{
  return (g_light_effect_mask >> 0x19 ^ 1) & 1;
}



/* ===== UNIT END 00425b88_light_manager_bullet_test_is_off ===== */
/* ===== UNIT BEGIN 00425ba4_light_manager_online BYTES=683 SHA256=9a67dee672923b12d50ed584c0f463ac9385ae997ad77fc6a993e485fa93c72b ===== */
/* 00425ba4 light_manager_online */

void light_manager_online(undefined1 module_type)

{
  /* wave 2: module_type selects which light events are marked pending. */
  switch(module_type) {
  case 0:
  case 1:
    g_light_event_pending_1 = 1;
    g_light_event_pending_3 = 1;
    g_light_event_pending_0 = 1;
    g_light_event_pending_2 = 1;
    return;
  case 2:
    g_light_event_pending_word2._1_1_ = 1;
    g_light_event_pending_word2._0_1_ = 1;
    return;
  case 3:
    g_light_event_pending_word2._3_1_ = 1;
    g_light_event_pending_word2._2_1_ = 1;
    return;
  case 4:
    g_light_event_pending_word4._1_1_ = 1;
    g_light_event_pending_word4._0_1_ = 1;
  }
  return;
}



/* ===== UNIT END 00425ba4_light_manager_online ===== */
/* ===== UNIT BEGIN 00425c1c_light_manager_offline BYTES=476 SHA256=d1f64338b92807b1fa79637143aaa28e78bd61282d0627764da59f6511bf6697 ===== */
/* 00425c1c light_manager_offline */

void light_manager_offline(byte module_type)

{
  /* wave 2: module_type selects which light events are marked pending. */
  if (module_type < 2) {
    g_light_event_pending_1 = 0;
    g_light_event_pending_3 = 0;
    g_light_event_pending_0 = 1;
    g_light_event_pending_2 = 1;
    return;
  }
  if (module_type == 2) {
    g_light_event_pending_word2._1_1_ = 0;
    g_light_event_pending_word2._0_1_ = 1;
    return;
  }
  return;
}



/* ===== UNIT END 00425c1c_light_manager_offline ===== */
/* ===== UNIT BEGIN 00425c70_light_manager_set_revive_progress BYTES=259 SHA256=281bdfe6896a5ccb867272eb69696e8d18f367f16c3260caa44933497acd7a1f ===== */
/* 00425c70 light_manager_set_revive_progress */

void light_manager_set_revive_progress(undefined2 revive_progress)

{
  /* wave 2: revive_progress is the value stored in g_light_revive_progress. */
  g_light_revive_progress = revive_progress;
  return;
}



/* ===== UNIT END 00425c70_light_manager_set_revive_progress ===== */
/* ===== UNIT BEGIN 00425c7c_light_manager_ir_recv_handler BYTES=161 SHA256=fbf4388e5ba882c4e4644babfac7653d1a0ded5c4eaa25146d579627c1e536d4 ===== */
/* 00425c7c light_manager_ir_recv_handler */

void light_manager_ir_recv_handler(void)

{
  g_light_effect_mask = g_light_effect_mask | 0x1000000;
  return;
}



/* ===== UNIT END 00425c7c_light_manager_ir_recv_handler ===== */
/* ===== UNIT BEGIN 00431f00_oled_clear_ll BYTES=191 SHA256=85930f7f961a2197d2423202a9a992cb509f54176960e011d2006a70c7bc56bb ===== */
/* 00431f00 oled_clear_ll */

void oled_clear_ll(char fill_on)

{
  if (g_oled_fd == -1) {
    return;
  }
  memset(&g_oled_ll_frame_buf,-(uint)(fill_on != '\0') & 0xff,0x400);
  return;
}



/* ===== UNIT END 00431f00_oled_clear_ll ===== */
/* ===== UNIT BEGIN 00431f38_oled_clear BYTES=141 SHA256=c3526ef8a727dbde580b4903f9b782116d1fd391586e17a3d02e9180cd9b8d98 ===== */
/* 00431f38 oled_clear */

void oled_clear(char fill_on)

{
  memset(&g_oled_frame_buf,-(uint)(fill_on != '\0') & 0xff,0x400);
  return;
}



/* ===== UNIT END 00431f38_oled_clear ===== */
/* ===== UNIT BEGIN 00431f58_oled_refresh BYTES=155 SHA256=e3ee2dc6a8c3cb94696f26337eff3aa5df7282c22f1cab0a93a729fb79e08130 ===== */
/* 00431f58 oled_refresh */

void oled_refresh(void)

{
  if (g_oled_fd == -1) {
    return;
  }
  write(g_oled_fd,&g_oled_frame_buf,0x400);
  return;
}



/* ===== UNIT END 00431f58_oled_refresh ===== */
/* ===== UNIT BEGIN 00431f80_oled_refresh_ll BYTES=164 SHA256=8cd4c136e2df03a3bbacc039bc31ec74a28ab98677cfb95000249194612c9a10 ===== */
/* 00431f80 oled_refresh_ll */

void oled_refresh_ll(void)

{
  if (g_oled_fd == -1) {
    return;
  }
  write(g_oled_fd,&g_oled_ll_frame_buf,0x400);
  return;
}



/* ===== UNIT END 00431f80_oled_refresh_ll ===== */
/* ===== UNIT BEGIN 00431fa8_oled_draw_point BYTES=926 SHA256=475182b36becb1cb6330c693a39e1df701d89c037da87b9c1ea1f44e18147e8f ===== */
/* 00431fa8 oled_draw_point */

void oled_draw_point(char ll_layer,byte page_y,uint x_pos,char set_pixel)

{
  uint byte_col;
  byte *p_pixel_byte;
  undefined *p_frame_buf;
  byte bit_mask;
  
  if ((-1 < (char)page_y) && (byte_col = (x_pos & 0xff) >> 3, (x_pos & 0xff) < 0x40)) {
    bit_mask = (byte)(1 << (x_pos & 7));
    if (set_pixel == '\0') {
      if (ll_layer == '\0') {
        p_frame_buf = &g_oled_frame_buf;
      }
      else {
        p_frame_buf = &g_oled_ll_frame_buf;
      }
      p_pixel_byte = p_frame_buf + (uint)page_y * 8 + byte_col;
      bit_mask = ~bit_mask & *p_pixel_byte;
    }
    else {
      if (ll_layer == '\0') {
        p_frame_buf = &g_oled_frame_buf;
      }
      else {
        p_frame_buf = &g_oled_ll_frame_buf;
      }
      p_pixel_byte = p_frame_buf + (uint)page_y * 8 + byte_col;
      bit_mask = bit_mask | *p_pixel_byte;
    }
    *p_pixel_byte = bit_mask;
  }
  return;
}



/* ===== UNIT END 00431fa8_oled_draw_point ===== */
/* ===== UNIT BEGIN 00432050_oled_clear_frame BYTES=301 SHA256=59720ea3238663bac5a230bcbaea0019ba713c74017cb9812ae607c6cf821192 ===== */
/* 00432050 oled_clear_frame */

void oled_clear_frame(byte x0,byte y0,byte x1,byte y1,undefined1 draw_mode)

{
  byte y_coord;
  
  for (; y_coord = y0, x0 <= x1; x0 = x0 + 1) {
    for (; y_coord <= y1; y_coord = y_coord + 1) {
      oled_draw_point(0,x0,y_coord,draw_mode);
    }
  }
  return;
}



/* ===== UNIT END 00432050_oled_clear_frame ===== */
/* ===== UNIT BEGIN 004320e8_oled_show_char BYTES=1303 SHA256=9de2a3332f227dceb282a8011d6f7d1804535db40c26898fc2fad831bbb1e6d6 ===== */
/* 004320e8 oled_show_char */

void oled_show_char(undefined1 layer,char page_y,uint start_x,int ch,byte glyph_size,
                   char invert)

{
  uint glyph_idx;
  undefined1 *p_glyph;
  char pixel_on;
  uint row_idx;
  uint x_pos;
  char glyph_bits;
  uint glyph_size_i;
  uint row_end_x;
  
  glyph_size_i = (uint)glyph_size;
  glyph_idx = ch - 0x20U & 0xff;
  start_x = start_x & 0xff;
  row_idx = 0;
  x_pos = start_x;
  do {
    if ((((uint)(glyph_size >> 3) + (uint)((glyph_size & 7) != 0)) * (uint)(glyph_size >> 1) & 0xff) <=
        (row_idx & 0xff)) {
      return;
    }
    if (glyph_size_i == 0xc) {
      p_glyph = asc2_1206 + glyph_idx * 0xc;
    }
    else {
      if (glyph_size_i != 0x10) {
        return;
      }
      p_glyph = asc2_1608 + glyph_idx * 0x10;
    }
    row_end_x = x_pos + 8;
    glyph_bits = p_glyph[row_idx];
    do {
      pixel_on = invert;
      if (glyph_bits < '\0') {
        pixel_on = invert == '\0';
      }
      oled_draw_point(layer,page_y,x_pos,pixel_on);
      x_pos = x_pos + 1 & 0xff;
      glyph_bits = glyph_bits << 1;
      if (x_pos - start_x == glyph_size_i) {
        page_y = page_y + '\x01';
        x_pos = start_x;
        break;
      }
    } while (x_pos != (row_end_x & 0xff));
    row_idx = row_idx + 1;
  } while( true );
}



/* ===== UNIT END 004320e8_oled_show_char ===== */
/* ===== UNIT BEGIN 00432274_oled_show_char_box BYTES=1824 SHA256=cef4fa70c93315d64e62c93a1614efcdad6eb75145a2303f1c32fb24fcd2ae07 ===== */
/* 00432274 oled_show_char_box */

void oled_show_char_box(undefined1 layer,uint page_y,uint x_start,uint box_y0,byte box_x0,
                       byte box_h,byte box_w,byte ch,byte glyph_size,char invert)

{
  undefined1 *p_glyph;
  uint glyph_idx;
  uint x_cur;
  char pixel_on;
  uint glyph_size_i;
  uint bit_idx;
  uint glyph_bits;
  int row_idx;
  uint x_pos;
  
  glyph_size_i = (uint)glyph_size;
  x_start = x_start & 0xff;
  glyph_idx = ch - 0x20 & 0xff;
  page_y = page_y & 0xff;
  row_idx = 0;
  x_pos = x_start;
  do {
    if ((int)(((uint)(glyph_size >> 3) + (uint)((glyph_size & 7) != 0)) * (uint)(glyph_size >> 1) * 0x1000000
             ) >> 0x18 <= (int)(short)row_idx) {
      return;
    }
    if (glyph_size_i == 0xc) {
      p_glyph = asc2_1206 + glyph_idx * 0xc;
    }
    else {
      if (glyph_size_i != 0x10) {
        return;
      }
      p_glyph = asc2_1608 + glyph_idx * 0x10;
    }
    glyph_bits = (uint)(byte)p_glyph[row_idx];
    bit_idx = 0;
    do {
      x_cur = (bit_idx & 0xff) + x_pos & 0xff;
      if ((((page_y <= (box_y0 & 0xff) + (uint)box_h) &&
           (x_cur <= (uint)box_x0 + (uint)box_w)) && ((box_y0 & 0xff) <= page_y)) &&
         (((box_x0 <= x_cur && (-1 < (char)page_y)) && (x_cur < 0x40)))) {
        pixel_on = invert;
        if ((glyph_bits & 0x80) != 0) {
          pixel_on = invert == '\0';
        }
        oled_draw_point(layer,page_y,x_cur,pixel_on);
      }
      x_cur = (x_pos + 1 & 0xff) + (bit_idx & 0xff) & 0xff;
      glyph_bits = (int)(glyph_bits << 0x11) >> 0x10;
      if (x_cur - x_start == glyph_size_i) {
        page_y = page_y + 1 & 0xff;
        x_cur = x_start;
        break;
      }
      bit_idx = (int)((bit_idx + 1) * 0x10000) >> 0x10;
    } while (bit_idx != 8);
    row_idx = row_idx + 1;
    x_pos = x_cur;
  } while( true );
}



/* ===== UNIT END 00432274_oled_show_char_box ===== */
/* ===== UNIT BEGIN 004324e0_oled_show_num BYTES=1279 SHA256=d622b3f483471a645f334eff703784433a9edb8a91d01f255187ba1ff7b51c57 ===== */
/* 004324e0 oled_show_num */

/* WARNING: Removing unreachable block (ram,0x00432598) */

void oled_show_num(char x_pos,undefined1 page_y,uint value,uint digits,byte glyph_size)

{
  bool started;
  uint digit_scale;
  uint dec_place;
  char draw_x;
  int glyph_ch;
  uint digit_idx;
  char space_x;
  int last_digit;
  
  digit_idx = 0;
  started = false;
  last_digit = (digits & 0xff) - 1;
  space_x = x_pos;
  do {
    if ((digits & 0xff) <= (digit_idx & 0xff)) {
      return;
    }
    dec_place = last_digit - (digit_idx & 0xff) & 0xff;
    digit_scale = 1;
    while (dec_place = dec_place - 1 & 0xff, dec_place != 0xff) {
      digit_scale = digit_scale * 10;
    }
    if ((digit_scale & 0xffff) == 0) {
      trap(0x1c00);
    }
    digit_scale = (value / (digit_scale & 0xffff)) % 10;
    if ((started) || (last_digit <= (int)digit_idx)) {
LAB_004325d8:
      glyph_ch = digit_scale + 0x30;
      draw_x = x_pos;
    }
    else {
      if (digit_scale != 0) {
        started = true;
        goto LAB_004325d8;
      }
      glyph_ch = 0x20;
      draw_x = space_x;
    }
    digit_idx = digit_idx + 1;
    oled_show_char(0,draw_x,page_y,glyph_ch,glyph_size,0);
    space_x = space_x + (glyph_size >> 1);
    x_pos = x_pos + (glyph_size >> 1);
  } while( true );
}



/* ===== UNIT END 004324e0_oled_show_num ===== */
/* ===== UNIT BEGIN 0043263c_oled_show_string BYTES=896 SHA256=9b328eecd065b1d852dabfbc188484f3c8ba0f34ec1cfeb36f81d942874763d7 ===== */
/* 0043263c oled_show_string */

void oled_show_string(int x_start,uint page_y,byte *str,uint glyph_size,char invert)

{
  uint x_cursor;
  uint x_pos;
  uint half_width;
  
  glyph_size = glyph_size & 0xff;
  x_cursor = x_start + 2;
  half_width = glyph_size >> 1;
  page_y = page_y & 0xff;
  while( true ) {
    x_pos = x_cursor & 0xff;
    if (0x5e < *str - 0x20) break;
    if ((int)(0x80 - half_width) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
    }
    x_cursor = x_pos + half_width;
    oled_show_char(0,x_pos,page_y,(uint)*str,glyph_size,invert);
    str = str + 1;
  }
  if (invert == '\x01') {
    for (; (int)x_pos < (int)(0x80 - half_width); x_pos = x_pos + half_width & 0xff) {
      oled_show_char(0,x_pos,page_y,0x20,glyph_size,1);
    }
  }
  return;
}



/* ===== UNIT END 0043263c_oled_show_string ===== */
/* ===== UNIT BEGIN 00432760_oled_printf_ll BYTES=1752 SHA256=1f46515eaf0a82f20d09fb20270ee7433a4b2d247d67cf06f766763a0554fe53 ===== */
/* 00432760 oled_printf_ll */

void oled_printf_ll(uint x_start,uint page_y,uint glyph_size,char *fmt,undefined4 fmt_args)

{
  size_t fmt_len;
  byte line_len;
  uint half_width;
  int pad_off;
  byte *p_line_len;
  uint x_pos;
  uint char_idx;
  
  glyph_size = glyph_size & 0xff;
  page_y = page_y & 0xff;
  if (glyph_size == 0xc) {
    p_oled_line_len_tab_ptr = &g_oled_line_len_tab_12;
  }
  else {
    if (glyph_size != 0x10) {
      return;
    }
    p_oled_line_len_tab_ptr = &g_oled_line_len_tab_16;
  }
  vsprintf(&g_oled_printf_buf,fmt,&fmt_args);
  fmt_len = strlen(&g_oled_printf_buf);
  if (glyph_size == 0) {
    trap(0x1c00);
  }
  pad_off = 0;
  p_line_len = p_oled_line_len_tab_ptr + page_y / glyph_size;
  while( true ) {
    half_width = (fmt_len & 0xff) + pad_off & 0xff;
    pad_off = pad_off + 1;
    if (*p_line_len <= half_width) break;
    (&g_oled_printf_buf)[half_width] = 0x20;
  }
  (&g_oled_printf_buf)[half_width] = 0;
  half_width = glyph_size >> 1;
  if (half_width == 0) {
    trap(0x1c00);
  }
  line_len = (byte)fmt_len;
  if (0x80 / half_width < (fmt_len & 0xff)) {
    line_len = (byte)(0x80 / half_width);
  }
  *p_line_len = line_len;
  char_idx = 0;
  while( true ) {
    x_pos = x_start & 0xff;
    if (0x5e < (byte)((&g_oled_printf_buf)[char_idx] - 0x20)) break;
    if ((int)(0x80 - half_width) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
      oled_clear_ll(0);
    }
    x_start = x_pos + half_width;
    oled_show_char(1,x_pos,page_y,(&g_oled_printf_buf)[char_idx],glyph_size,0);
    char_idx = char_idx + 1 & 0xff;
  }
  write(g_oled_fd,&g_oled_ll_frame_buf,0x400);
  return;
}



/* ===== UNIT END 00432760_oled_printf_ll ===== */
/* ===== UNIT BEGIN 00432948_oled_show_stringf BYTES=1076 SHA256=7a6c8a6fde0275342cd23e5dcb7864b2a911d699b53a31f4fbd633e084204a84 ===== */
/* 00432948 oled_show_stringf */

void oled_show_stringf(uint x_start,uint page_y,uint glyph_size,undefined1 invert,char *fmt,
                      undefined4 fmt_args)

{
  uint x_cursor;
  uint x_pos;
  byte *p_char;
  unsigned char __pad16[16]; unsigned char __frame[270];
#define text_buf (*( byte (*)[127] )( __frame + 0 ))
#define text_end (*( undefined1 * )( __frame + 127 ))

  undefined1 *p_args;
  
  glyph_size = glyph_size & 0xff;
  page_y = page_y & 0xff;
  p_args = (undefined1 *)&fmt_args;
  x_cursor = (x_start & 0xff) + 2;
  vsnprintf((char *)text_buf,0x80,fmt,p_args);
  text_end = 0;
  p_char = text_buf;
  while( true ) {
    x_pos = x_cursor & 0xff;
    if (0x5e < *p_char - 0x20) break;
    if ((int)(0x80 - (glyph_size >> 1)) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
    }
    x_cursor = x_pos + (glyph_size >> 1);
    oled_show_char(0,x_pos,page_y,(uint)*p_char,glyph_size,invert);
    p_char = p_char + 1;
  }
  return;
}



/* ===== UNIT END 00432948_oled_show_stringf ===== */
/* ===== UNIT BEGIN 00432a50_oled_show_picture BYTES=1092 SHA256=1315f3393ed6597594439f7f1462fdec3f845eab38ea9ef13b24c4ec52f86fcd ===== */
/* 00432a50 oled_show_picture */

void oled_show_picture(char page_y,uint x_start,ushort *pic,char invert)

{
  ushort pic_height;
  ushort pic_width;
  char pixel_on;
  int data_idx;
  char data_byte;
  uint x_next;
  uint x_pos;
  uint bit_idx;
  
  pic_height = pic[1];
  pic_width = *pic;
  x_start = x_start & 0xff;
  data_idx = 0;
  x_pos = x_start;
  do {
    if (data_idx == ((uint)(pic_height >> 3) + (uint)((pic_height & 7) != 0)) * (uint)pic_width) {
      return;
    }
    data_byte = *(char *)(*(int_u *)(pic + 2) + data_idx);
    bit_idx = 0;
    do {
      pixel_on = invert;
      if (data_byte < '\0') {
        pixel_on = invert == '\0';
      }
      oled_draw_point(0,page_y,(bit_idx & 0xff) + x_pos & 0xff,pixel_on);
      x_next = (x_pos + 1 & 0xff) + (bit_idx & 0xff) & 0xff;
      data_byte = data_byte << 1;
      if (x_next - x_start == (uint)pic[1]) {
        page_y = page_y + '\x01';
        x_next = x_start;
        break;
      }
      bit_idx = bit_idx + 1;
    } while (bit_idx != 8);
    data_idx = data_idx + 1;
    x_pos = x_next;
  } while( true );
}



/* ===== UNIT END 00432a50_oled_show_picture ===== */
/* ===== UNIT BEGIN 00432cb0_oled_show_text BYTES=1054 SHA256=4186c4391e023439fbf37ee783f78a1a2b3600d478f7c9bfc55f99839385977d ===== */
/* 00432cb0 oled_show_text */

/* WARNING: Removing unreachable block (ram,0x00432d00) */

void oled_show_text(uint x_start,undefined4 reserved,uint width,uint height,byte line_gap,
                   char *str)

{
  size_t str_len;
  uint line_idx;
  uint y_pos;
  uint y_cur;
  uint chars_per_line;
  uint line_count;
  
  x_start = x_start & 0xff;
  str_len = strlen(str);
  chars_per_line = (width & 0xff) / 6;
  line_count = (str_len & 0xff) / chars_per_line;
  if (chars_per_line == 0) {
    trap(0x1c00);
  }
  if ((str_len & 0xff) % chars_per_line != 0) {
    line_count = line_count + 1 & 0xff;
  }
  if (line_count == 1) {
    x_start = x_start + (int)((width & 0xff) + (str_len & 0xff) * -6) / 2 & 0xff;
  }
  y_pos = (int)((height & 0xff) + (line_count - 1) * (-0xc - (uint)line_gap) + -0xc) / 2;
  for (line_idx = 0; y_cur = y_pos & 0xff, line_idx != line_count; line_idx = line_idx + 1 & 0xff) {
    y_pos = y_cur + (line_gap + 0xc & 0xff);
    show_text(chars_per_line,x_start,y_cur,str);
    str = str + chars_per_line;
  }
  return;
}



/* ===== UNIT END 00432cb0_oled_show_text ===== */
/* ===== UNIT BEGIN 00432dfc_oled_init BYTES=223 SHA256=ab452590fefe7beecd13351d6471f2768df883f9a107c18717ef2c92479b14fc ===== */
/* 00432dfc oled_init */

int oled_init(void)

{
  if (g_oled_fd < 0) {
    g_oled_fd = open("/dev/rm_oled",2);
  }
  if (-1 < g_oled_fd) {
    ioctl(g_oled_fd,0x20006b00);
    oled_clear_ll(0);
  }
  return g_oled_fd;
}



/* ===== UNIT END 00432dfc_oled_init ===== */
/* ===== UNIT BEGIN 00432e60_oled_enable BYTES=232 SHA256=f0dcb53383243b3e66113d0797da7ff913c4a35647c65a8c7fe5fb29ddab6519 ===== */
/* 00432e60 oled_enable */

int oled_enable(void)

{
  int fd;
  int result;
  
  fd = open("/dev/rm_oled",2);
  if (fd < 0) {
    result = -1;
  }
  else {
    result = ioctl(fd,0x20006b02);
    close(fd);
  }
  return result;
}



/* ===== UNIT END 00432e60_oled_enable ===== */
/* ===== UNIT BEGIN 00432ec8_oled_disable BYTES=234 SHA256=84274e51d21c64b60dc4e90ea58b0606d572b4339afada13fa70495e4542310d ===== */
/* 00432ec8 oled_disable */

int oled_disable(void)

{
  int fd;
  int result;
  
  fd = open("/dev/rm_oled",2);
  if (fd < 0) {
    result = -1;
  }
  else {
    result = ioctl(fd,0x20006b03);
    close(fd);
  }
  return result;
}



/* ===== UNIT END 00432ec8_oled_disable ===== */
/* ===== UNIT BEGIN 00432f30_buffer_ShowChinese1212 BYTES=1234 SHA256=24c583df2d257ad1759320fa42ae555dce33165d4e6e2948b20a3dbd4bf09d47 ===== */
/* 00432f30 buffer_ShowChinese1212 */

void buffer_ShowChinese1212(undefined1 layer,char page_y,byte x_start,char invert,byte *glyph_ptr)

{
  uint glyph_offset;
  char pixel_on;
  uint x_pos;
  int row_idx;
  char glyph_bits;
  int page_y_cur;
  int row_end_x;
  
  page_y_cur = (int)page_y;
  glyph_offset = ((*glyph_ptr + 0x50 & 0xff) * 0x5e + (glyph_ptr[1] - 0xa1)) * 0x18;
  if ((glyph_offset < 0x40001) && (glyph_offset <= CHINESE1212_LIB_SIZE - 0x18U)) {
    row_idx = 0;
    x_pos = (int)(char)x_start;
    do {
      row_end_x = x_pos + 8;
      glyph_bits = (&chinese1212)[row_idx + glyph_offset];
      do {
        if (-1 < page_y_cur) {
          pixel_on = invert;
          if (glyph_bits < '\0') {
            pixel_on = invert == '\0';
          }
          oled_draw_point(layer,page_y_cur,x_pos & 0xff,pixel_on);
        }
        x_pos = (int)((x_pos + 1) * 0x1000000) >> 0x18;
        glyph_bits = glyph_bits << 1;
        if (x_pos - x_start == 0xc) {
          page_y_cur = (page_y_cur + 1) * 0x1000000 >> 0x18;
          x_pos = (int)(char)x_start;
          break;
        }
      } while (x_pos != row_end_x * 0x1000000 >> 0x18);
      row_idx = row_idx + 1;
    } while (row_idx != 0x18);
  }
  return;
}



/* ===== UNIT END 00432f30_buffer_ShowChinese1212 ===== */
/* ===== UNIT BEGIN 004330c8_buffer_ShowChinese1212_box BYTES=1698 SHA256=9896bc9d94910f592df8b0baf9baa44d6a0eb0669f8e5ffe6cd339554c713f19 ===== */
/* 004330c8 buffer_ShowChinese1212_box */

void buffer_ShowChinese1212_box
               (undefined1 layer,char page_y,byte x_start,uint box_y0,byte box_x0,byte box_h,
               byte box_w,char invert,byte *glyph_ptr)

{
  uint glyph_offset;
  uint x_pos;
  int x_cur;
  char pixel_on;
  uint bit_idx;
  char glyph_bits;
  uint x_base;
  int row_idx;
  int page_y_cur;
  
  page_y_cur = (int)page_y;
  glyph_offset = ((*glyph_ptr + 0x50 & 0xff) * 0x5e + (glyph_ptr[1] - 0xa1)) * 0x18;
  if ((glyph_offset < 0x40001) && (glyph_offset <= CHINESE1212_LIB_SIZE - 0x18U)) {
    row_idx = 0;
    x_pos = (int)(char)x_start;
    do {
      x_base = x_pos & 0xff;
      glyph_bits = (&chinese1212)[row_idx + glyph_offset];
      bit_idx = 0;
      do {
        x_pos = (bit_idx & 0xff) + x_base;
        x_cur = (int)(char)x_pos;
        if ((((page_y_cur <= (int)((box_y0 & 0xff) + (uint)box_h)) &&
             (x_cur <= (int)((uint)box_x0 + (uint)box_w))) && ((int)(box_y0 & 0xff) <= page_y_cur))
           && ((((int)(uint)box_x0 <= x_cur && (-1 < page_y_cur)) && ((x_pos & 0xff) < 0x40)))) {
          pixel_on = invert;
          if (glyph_bits < '\0') {
            pixel_on = invert == '\0';
          }
          oled_draw_point(layer,page_y_cur,x_cur,pixel_on);
        }
        x_pos = (int)(((bit_idx & 0xff) + x_base + 1) * 0x1000000) >> 0x18;
        glyph_bits = glyph_bits << 1;
        if (x_pos - x_start == 0xc) {
          page_y_cur = (page_y_cur + 1) * 0x1000000 >> 0x18;
          x_pos = (int)(char)x_start;
          break;
        }
        bit_idx = bit_idx + 1;
      } while (bit_idx != 8);
      row_idx = row_idx + 1;
    } while (row_idx != 0x18);
  }
  return;
}



/* ===== UNIT END 004330c8_buffer_ShowChinese1212_box ===== */
/* ===== UNIT BEGIN 00433304_buffer_rendeText BYTES=694 SHA256=36f160998aacc7b931083e2ffdd315d7e29575df1b53c27ec38a634f684d2754 ===== */
/* 00433304 buffer_rendeText */

void buffer_rendeText(undefined1 layer,char x_start,undefined1 page_y,char invert,byte len,
                     int str_ptr)

{
  uint x_pos;
  uint ch;
  int char_idx;
  
  char_idx = 0;
  while (char_idx < (int)(uint)len) {
    ch = (uint)*(byte *)(str_ptr + char_idx);
    x_pos = char_idx * 6 + (int)x_start;
    if (ch - 0x20 < 0x5e) {
      oled_show_char(layer,x_pos & 0xff,page_y,ch,0xc,invert);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212
                (layer,(int)(x_pos * 0x1000000) >> 0x18,(int)invert,page_y,
                 (byte *)(str_ptr + char_idx));
      char_idx = char_idx + 2;
    }
  }
  return;
}



/* ===== UNIT END 00433304_buffer_rendeText ===== */
/* ===== UNIT BEGIN 004333fc_buffer_TextPrintf BYTES=1262 SHA256=692fac780a847ce8eacb67fa41de244f842cbc8af5be02327604aef6b08839f9 ===== */
/* 004333fc buffer_TextPrintf */

void buffer_TextPrintf(char layer,uint x_start,byte page_y,undefined1 invert,char *fmt,
                      undefined4 fmt_args)

{
  uint fmt_len;
  uint x_pos;
  uint ch;
  int char_idx;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define text_buf (*( byte (*)[128] )( __frame + 0 ))
  undefined1 *p_args;
  
  if (page_y < 0xc) {
    page_y = 0;
  }
  else if (page_y < 0x18) {
    page_y = 0xd;
  }
  else if (page_y < 0x24) {
    page_y = 0x1a;
  }
  else if (page_y < 0x30) {
    page_y = 0x27;
  }
  else if (page_y < 0x3c) {
    page_y = 0x34;
  }
  memset(text_buf,0,0x80);
  p_args = (undefined1 *)&fmt_args;
  fmt_len = vsnprintf((char *)text_buf,0x80,fmt,p_args);
  char_idx = 0;
  while (char_idx < (int)(fmt_len & 0xff)) {
    ch = (uint)text_buf[char_idx];
    x_pos = (x_start & 0xff) + char_idx * 6;
    if (ch - 0x20 < 0x5e) {
      oled_show_char(layer,x_pos & 0xff,page_y,ch,0xc,invert);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212
                (layer,(int)(x_pos * 0x1000000) >> 0x18,(int)(char)page_y,invert,
                 text_buf + char_idx);
      char_idx = char_idx + 2;
    }
  }
  if (layer == '\x01') {
    oled_refresh_ll();
  }
  return;
}



/* ===== UNIT END 004333fc_buffer_TextPrintf ===== */
/* ===== UNIT BEGIN 00433578_scroll_text BYTES=3079 SHA256=ebc4c31aef1e32156eaff9ba3f0f72f7796122de1a3f4330fede300ec7d5f855 ===== */
/* 00433578 scroll_text */

/* WARNING: Removing unreachable block (ram,0x0043365c) */

void scroll_text(char *scroll_state,byte x_start,byte y_start,byte box_w,uint align_mode,int scroll_step,
                char *fmt,undefined4 fmt_args)

{
  int text_width_i;
  size_t text_len;
  byte *p_char;
  int char_off;
  int row_off;
  uint y_origin;
  uint text_offset;
  uint box_width;
  uint x_origin;
  char text_buf [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
  undefined1 *p_args;
  
  y_origin = (uint)y_start;
  x_origin = (uint)x_start;
  box_width = (uint)box_w;
  p_args = (undefined1 *)&fmt_args;
  vsnprintf(text_buf,0x80,fmt,p_args);
  text_width_i = strncmp(text_buf,scroll_state,0x80);
  if ((((text_width_i != 0) || (scroll_state[0x8d] == '\0')) || ((byte)scroll_state[0x8c] != align_mode)) ||
     ((((int)scroll_state[0x80] != x_origin || ((int)scroll_state[0x81] != y_origin)) ||
      (((byte)scroll_state[0x82] != box_width || (*(int_u *)(scroll_state + 0x84) != scroll_step)))))) {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    memset(scroll_state,0,0x94);
    *(int_u *)(scroll_state + 0x90) = now_timeval.tv_usec / 1000 + now_timeval.tv_sec * 1000;
    *(int_u *)(scroll_state + 0x84) = scroll_step;
    scroll_state[0x8d] = '\x01';
    scroll_state[0x80] = x_start;
    scroll_state[0x81] = y_start;
    scroll_state[0x82] = box_w;
    scroll_state[0x8c] = (char)align_mode;
    strcpy(scroll_state,text_buf);
    text_len = strlen(scroll_state);
    text_width_i = ((text_len & 0xff) * 6 - (uint)(byte)scroll_state[0x82]) * 0x10000;
    text_offset = text_width_i >> 0x10;
    if ((int)text_offset < 0) {
      if (align_mode == 2) {
        text_offset = (int)(text_offset - (text_width_i >> 0x1f)) >> 1;
      }
      else {
        text_offset = text_offset & -(uint)(align_mode == 1);
      }
    }
    else {
      text_offset = 0;
    }
    text_width_i = 0;
    oled_clear_frame(x_origin,y_origin,x_origin + box_width & 0xff,y_origin + 0xc & 0xff,0);
    do {
      p_char = (byte *)(scroll_state + text_width_i);
      if ((int)(text_len & 0xff) <= text_width_i) {
        return;
      }
      x_origin = (uint)*p_char;
      y_origin = (uint)(byte)scroll_state[0x80];
      if (x_origin - 0x20 < 0x5e) {
        oled_show_char_box(0,(y_origin - text_offset) + text_width_i * 6 & 0xff,scroll_state[0x81],y_origin,scroll_state[0x81],
                           scroll_state[0x82],0xc,x_origin,0xc,0);
        char_off = text_width_i << 1;
      }
      else {
        char_off = text_width_i * 6;
        text_width_i = text_width_i + 1;
        buffer_ShowChinese1212_box
                  (0,(int)(((y_origin - text_offset) + char_off) * 0x1000000) >> 0x18,(int)scroll_state[0x81],y_origin,
                   scroll_state[0x81],scroll_state[0x82],0xc,0,p_char);
        char_off = text_width_i * 2;
      }
      row_off = text_width_i * 8;
      text_width_i = text_width_i + 1;
    } while (row_off - char_off <= (int)(box_width + 0x18));
  }
  return;
}



/* ===== UNIT END 00433578_scroll_text ===== */
/* ===== UNIT BEGIN 00433834_scroll_text_clear BYTES=125 SHA256=52f2adcc12b992f68097b319fb8641683f0a5bed61b90a77d69484feb8ec3cba ===== */
/* 00433834 scroll_text_clear */

void scroll_text_clear(void *scroll_state)

{
  memset(scroll_state,0,0x94);
  return;
}



/* ===== UNIT END 00433834_scroll_text_clear ===== */
/* ===== UNIT BEGIN 00433840_scroll_text_change BYTES=955 SHA256=3871d8ffadf3f204efefd73b11d39a6d76dc808ca135a0e1af90fd194a98e9a3 ===== */
/* 00433840 scroll_text_change */

/* WARNING: Removing unreachable block (ram,0x004338b4) */

void scroll_text_change(char *scroll_state,char *fmt,undefined4 fmt_arg0,undefined4 fmt_arg1)

{
  size_t new_len;
  size_t state_len;
  undefined4 va_arg0;
  undefined4 va_arg1;
  char text_buf [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
  undefined4 *p_args;
  
  p_args = &va_arg0;
  va_arg0 = fmt_arg0;
  va_arg1 = fmt_arg1;
  vsnprintf(text_buf,0x80,fmt,p_args);
  strcpy(scroll_state,text_buf);
  new_len = strlen(text_buf);
  state_len = strlen(scroll_state);
  if (new_len != state_len) {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    scroll_state[0x88] = '\0';
    scroll_state[0x89] = '\0';
    scroll_state[0x8a] = '\0';
    scroll_state[0x8b] = '\0';
    *(int_u *)(scroll_state + 0x90) = now_timeval.tv_usec / 1000 + now_timeval.tv_sec * 1000;
  }
  return;
}



/* ===== UNIT END 00433840_scroll_text_change ===== */
/* ===== UNIT BEGIN 004338f0_scroll_text_refresh BYTES=4591 SHA256=902a75b86fa9d98ad4a0b497529457670a8b69077e2f365dfc3008542aa391c1 ===== */
/* 004338f0 scroll_text_refresh */

/* WARNING: Removing unreachable block (ram,0x0043394c) */

void scroll_text_refresh(char *scroll_state)

{
  byte box_w;
  longlong now_ms64;
  size_t text_len;
  int draw_x;
  byte *p_char;
  uint ch_code;
  uint now_ms;
  int counter;
  uint offset_or_x;
  int phase_idx;
  int text_len_i;
  int scroll_off;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_timeval (*( timeval * )( __frame + 0 ))
#define scroll_phases (*( short (*)[6] )( __frame + 8 ))

  /* Scroll state layout: text at +0, x/y/width at +0x80..0x82, step at +0x84,
     scroll counter at +0x88, alignment at +0x8c, timestamp at +0x90. */
  text_len = strlen(scroll_state);
  box_w = scroll_state[0x82];
  if (scroll_state[0x8d] != '\0') {
    gettimeofday(&now_timeval,(__timezone_ptr_t)0x0);
    now_ms64 = (longlong)now_timeval.tv_sec * 1000 + (longlong)(now_timeval.tv_usec / 1000);
    now_ms = (uint)now_ms64;
    if (((uint)((ulonglong)now_ms64 >> 0x20) != (uint)(now_ms < now_ms - *(int_u *)(scroll_state + 0x90))) ||
       (*(uint *)(scroll_state + 0x84) <= now_ms - *(int_u *)(scroll_state + 0x90))) {
      counter = ((text_len * 6 & 0xffff) - (uint)box_w) * 0x10000;
      offset_or_x = counter >> 0x10;
      oled_clear_frame(scroll_state[0x80],scroll_state[0x81],scroll_state[0x80] + scroll_state[0x82],
                       scroll_state[0x81] + '\f',0);
      text_len_i = (int)(short)text_len;
      if ((int)offset_or_x < 1) {
        if (scroll_state[0x8c] == '\x02') {
          offset_or_x = (uint)(short)((int)(offset_or_x - (counter >> 0x1f)) >> 1);
        }
        else {
          offset_or_x = offset_or_x & -(uint)(scroll_state[0x8c] == '\x01');
        }
        counter = 0;
        while (counter < text_len_i) {
          ch_code = (uint)(byte)scroll_state[counter];
          now_ms = (uint)(byte)scroll_state[0x80];
          if (ch_code - 0x20 < 0x5e) {
            oled_show_char_box(0,(now_ms - offset_or_x) + counter * 6 & 0xff,scroll_state[0x81],now_ms,
                               scroll_state[0x81],scroll_state[0x82],0xc,ch_code,0xc,0);
            counter = counter + 1;
          }
          else {
            buffer_ShowChinese1212_box
                      (0,(int)(((now_ms - offset_or_x) + counter * 6) * 0x1000000) >> 0x18,(int)scroll_state[0x81]
                       ,now_ms,scroll_state[0x81],scroll_state[0x82],0xc,0,scroll_state + counter);
            counter = counter + 2;
          }
        }
      }
      else {
        counter = *(int_u *)(scroll_state + 0x88);
        offset_or_x = (int)(short)(text_len * 6) + 6;
        if (offset_or_x == 0) {
          trap(0x1c00);
        }
        *(uint *)(scroll_state + 0x88) = counter + 1U;
        *(uint *)(scroll_state + 0x90) = now_ms;
        phase_idx = 0;
        scroll_phases[0] = (short)((counter + 1U) % offset_or_x);
        scroll_phases[1] = scroll_phases[0] - (short)offset_or_x;
        do {
          for (counter = 0; counter < text_len_i; counter = counter + 1) {
            box_w = scroll_state[0x80];
            scroll_off = (int)*(short_u *)((int)scroll_phases + phase_idx);
            draw_x = ((char)box_w - scroll_off) + counter * 6;
            now_ms = (uint)(byte)scroll_state[0x82];
            if ((int)(now_ms + 0x18) < draw_x) break;
            p_char = (byte *)(scroll_state + counter);
            if (((char)box_w + -0x18 <= draw_x) || (0x5d < (byte)(*p_char - 0x20))) {
              offset_or_x = (uint)box_w;
              if (*p_char - 0x20 < 0x5e) {
                oled_show_char_box(0,(offset_or_x - scroll_off) + counter * 6 & 0xff,scroll_state[0x81],offset_or_x,
                                   scroll_state[0x81],now_ms,0xc,(uint)*p_char,0xc,0);
              }
              else {
                draw_x = counter * 6;
                counter = counter + 1;
                buffer_ShowChinese1212_box
                          (0,(int)(((offset_or_x - scroll_off) + draw_x) * 0x1000000) >> 0x18,
                           (int)scroll_state[0x81],offset_or_x,scroll_state[0x81],now_ms,0xc,0,p_char);
              }
              if (counter == text_len_i + -1) {
                oled_show_char_box(0,((uint)(byte)scroll_state[0x80] - scroll_off) + text_len_i * 6 & 0xff,
                                   scroll_state[0x81],(uint)(byte)scroll_state[0x80],scroll_state[0x81],
                                   scroll_state[0x82],0xc,0x20,0xc,0);
              }
            }
          }
          phase_idx = phase_idx + 2;
        } while (phase_idx != 4);
      }
    }
  }
  return;
}



/* ===== UNIT END 004338f0_scroll_text_refresh ===== */
/* ===== UNIT BEGIN 00439190_display_total_info BYTES=934 SHA256=bb07175f337d29e39740da3ab6b8ae0eefb7b9d87559c9961f948bc1331bd2b5 ===== */
/* 00439190 display_total_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void display_total_info(char debug_level,uint atca_status,char *label,int data,byte data_len)

{
  bool loop_flag;
  int data_idx;
  uint len;
  char hex_buf [20];
  
  len = (uint)data_len;
  if ((debug_flag == debug_level) || (debug_level == '\0')) {
    sprintf(&g_display_info_buf,"atca_status=%02x ",atca_status & 0xff);
    if (label != (char *)0x0) {
      strncat(&g_display_info_buf,label,0x1ff);
    }
    if ((data != 0) && (len != 0)) {
      data_idx = 0;
      loop_flag = len != 0;
      while (loop_flag) {
        sprintf(hex_buf,"%02x ",(uint)*(byte *)(data + data_idx));
        data_idx = data_idx + 1;
        strcat(&g_display_info_buf,hex_buf);
        loop_flag = data_idx < (int)len;
      }
    }
    strcat(&g_display_info_buf,"\r\n");
    printf(&g_display_info_buf);
  }
  return;
}



/* ===== UNIT END 00439190_display_total_info ===== */
