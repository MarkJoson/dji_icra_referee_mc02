/* 0042a8c0 server_test_cmd_0x1414_cb (was FUN_0042a8c0) */
#define k_server_test_reply_size 0x2c
#define k_server_test_cmd 0x1414
void server_test_cmd_0x1414_cb(undefined4 unused,int pkt) __asm__("FUN_0042a8c0");
void server_test_cmd_0x1414_cb(undefined4 unused,int pkt)

{
  uint cmd_word;
  int fun_en;
  char *ssid;
  undefined4 fun_en_ret;
  unsigned char __pad16[16]; unsigned char __frame[5156];
#define reply_cmd (*( undefined4 * )( __frame + 0 ))
#define reply_b0 (*( undefined1 * )( __frame + 4 ))
#define reply_b1 (*( undefined1 * )( __frame + 5 ))
#define reply_b2 (*( undefined1 * )( __frame + 6 ))
#define reply_b3 (*( undefined1 * )( __frame + 7 ))

  char ssid_buf [36];
  undefined1 cfg [28];
  
  cmd_word = *(uint *)(pkt + 0xf);
  switch(cmd_word << 0x18 | cmd_word >> 0x18 | cmd_word >> 8 & 0xff00 | (cmd_word & 0xff00) << 8) {
  case 0:
    system("reboot");
    break;
  case 1:
                    /* WARNING: Subroutine does not return */
    exit(0);
  case 2:
    if (*(char *)(pkt + 0x13) != '\0') {
      sysparam_set_robotid();
    }
    if (*(char *)(pkt + 0x14) != '\0') {
      sysparam_set_robottype();
    }
    camera_update_channel();
    sysparam_save();
    break;
  case 3:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x3000000;
    reply_b0 = sysparam_get_robotid();
    reply_b1 = sysparam_get_robottype();
    goto LAB_0042ab28;
  case 4:
    fun_en = sysparam_get_fun_en(0);
    if ((fun_en == 0) && (*(char *)(pkt + 0x13) != '\0')) {
      sysparam_set_fun_en();
      enter_offline_mode();
    }
    else {
      fun_en = sysparam_get_fun_en(0);
      if ((fun_en != 0) && (*(char *)(pkt + 0x13) == '\0')) {
        sysparam_set_fun_en(0,0);
      }
    }
    break;
  case 5:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x5000000;
    reply_b0 = sysparam_get_fun_en(0);
    goto LAB_0042ab28;
  case 6:
    sysparam_set_remember_ssid("kamin_test_ap");
    prepare_work_mode(7);
    break;
  case 7:
    wifi_scan_ssid_test_set(*(undefined1 *)(pkt + 0x13));
    break;
  case 8:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x8000000;
    reply_b0 = WIFI_GetScanStatus();
    reply_b1 = WIFI_GetCurSignal();
    reply_b2 = WIFI_GetCurRssi();
    reply_b3 = WIFI_GetCurConnSsidType();
    ssid = (char *)WIFI_GetCurSsid();
    strncpy(ssid_buf,ssid,0x20);
    goto LAB_0042ab28;
  case 9:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0x9000000;
    get_key_raw_value(&reply_b0,&reply_b1,&reply_b2,&reply_b3);
    goto LAB_0042ab28;
  case 10:
    memset(&reply_cmd,0,k_server_test_reply_size);
    reply_cmd = 0xa000000;
    reply_b0 = get_ir_code_verify();
LAB_0042ab28:
    protocol_sendcfg_receiver
              (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
               *(byte *)(pkt + 9) & 0x1f);
    protocol_sendcfg_version(cfg,1);
    protocol_sendcfg_attr(cfg,2,500,1,0);
    protocol_send(cfg,k_server_test_cmd,&reply_cmd,k_server_test_reply_size);
    break;
  case 0xb:
    oled_clear(*(undefined1 *)(pkt + 0x13));
    oled_refresh();
    break;
  case 0xc:
    set_serverport(*(undefined1 *)(pkt + 0x13));
    break;
  case 0xd:
    if ((*(byte *)(pkt + 0x13) < 2) &&
       (cmd_word = sysparam_get_fun_en(2), *(byte *)(pkt + 0x13) != cmd_word)) {
      sysparam_set_fun_en(2,0);
      sysparam_save();
      fun_en_ret = sysparam_get_fun_en(2);
      language_update(fun_en_ret);
    }
  }
  return;
}


