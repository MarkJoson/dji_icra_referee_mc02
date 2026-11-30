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


