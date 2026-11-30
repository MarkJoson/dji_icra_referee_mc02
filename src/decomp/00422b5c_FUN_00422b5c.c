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


