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


