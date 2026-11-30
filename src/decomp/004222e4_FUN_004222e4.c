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


