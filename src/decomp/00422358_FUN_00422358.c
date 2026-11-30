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


