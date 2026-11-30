/* 0041c420 gui_set_page_handle */

#define k_cmd_set_page 0x1413
void gui_set_page_handle(undefined4 ctx,int req) /* ctx: unused, req: set page request packet */

{
  uint enter_rc; /* enter page return code */
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define rc_be (*( uint (*)[2] )( __frame + 0 )) /* big-endian return code */
  enter_rc = UiPageEnterPageLine(req + 0xf,*(undefined1 *)(req + 0x23),
                              *(undefined1 *)(req + 0x24));
  if (enter_rc == 0) {
    g_ui_key_idle_timer = 0;
  }
  rc_be[0] = enter_rc << 0x18 | enter_rc >> 0x18 | enter_rc >> 8 & 0xff00 | (enter_rc & 0xff00) << 8;
  protocol_sendcfg_receiver
            (cfg_buf,*(undefined1 *)(req + 8),*(byte *)(req + 9) >> 5,
             *(byte *)(req + 9) & 0x1f);
  protocol_send_v0(cfg_buf,k_cmd_set_page,rc_be,4);
  return;
}


