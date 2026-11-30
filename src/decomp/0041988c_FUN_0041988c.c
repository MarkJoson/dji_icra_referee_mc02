/* 0041988c FUN_0041988c */

void FUN_0041988c(int param_1)

{
  int iVar1;
  uint uVar2;
  unsigned char __pad16[16]; unsigned char __frame[275];
#define local_30 (*( uint * )( __frame + 0 ))
#define local_2c (*( undefined2 * )( __frame + 4 ))

  undefined4 *local_18;
  undefined4 *local_14;
  
  CommonUiRefresh();
  iVar1 = UiPageGetEvent(param_1,4);
  if (iVar1 != 0) {
    switch(*(char *)(param_1 + 4) + -1) {
    case '\0':
      DAT_0048af5c = 1;
      break;
    case '\x01':
      DAT_0048af5c = 2;
      break;
    case '\x02':
      DAT_0048af5c = 0xf;
      break;
    case '\x03':
      DAT_0048af5c = 3;
      break;
    case '\x04':
      DAT_0048af5c = 4;
      break;
    case '\x05':
      DAT_0048af5c = 5;
      break;
    case '\x06':
      DAT_0048af5c = 6;
      break;
    case '\a':
      DAT_0048af5c = 0xe;
      break;
    case '\b':
      DAT_0048af5c = 0x10;
      break;
    case '\t':
      DAT_0048af5c = 0x20;
      break;
    case '\n':
      DAT_0048af5c = 0x21;
      break;
    case '\v':
      DAT_0048af5c = 0x22;
      break;
    default:
      goto switchD_004198ec_default;
    }
    oled_clear(0);
    if (DAT_0048af5c == 1) {
      UiPageDynamicInit(&local_14,4,0);
      if (local_14 == (undefined4 *)0x0) {
        return;
      }
      *local_14 = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)local_14 + 5) = 4;
      *(undefined1 *)(local_14 + 1) = 1;
      local_30 = 0;
      local_2c = 0;
      local_18 = (undefined4 *)0x0;
      uVar2 = sysparam_get_appver();
      sprintf((char *)local_14[5],"APP:%d.%d.%d.%d",uVar2 >> 0x18,uVar2 >> 0x10 & 0xff,
              uVar2 >> 8 & 0xff,uVar2 & 0xff);
      uVar2 = sysparam_get_loaderver();
      sprintf((char *)local_14[6],"Loader:%d.%d.%d.%d",uVar2 >> 0x18,uVar2 >> 0x10 & 0xff,
              uVar2 >> 8 & 0xff,uVar2 & 0xff);
      iVar1 = WIFI_GetCurRssi();
      if (iVar1 != 0) {
        wifi_get_ip(&local_18);
      }
      sprintf((char *)local_14[7],"IP  %d.%d.%d.%d",(uint)local_18 >> 0x18,
              (uint)local_18 >> 0x10 & 0xff,(uint)local_18 >> 8 & 0xff,(uint)local_18 & 0xff);
      wifi_get_mac(&local_30);
      sprintf((char *)local_14[8],"MAC %02X:%02X:%02X:%02X:%02X:%02X",local_30 >> 0x18,
              local_30 >> 0x10 & 0xff,local_30 >> 8 & 0xff,local_30 & 0xff,(uint)local_2c._0_1_,
              (uint)(byte)local_2c);
      *(undefined1 *)((int)local_14 + 5) = 4;
      CommonUiRefresh();
    }
    else {
      memset(&DAT_0048af60,0,0x40);
      event_subscribe(ui_list_subs,0x80,0x29,0,FUN_0041853c);
      protocol_sendcfg_receiver(&local_30,DAT_0048af5c & 0xff,7,0x1f);
      protocol_send_v0(&local_30,0x80,0,0);
      UiTips(param_1,TIPS_FOR_READ_VERSION,500,0);
      event_msg_process(ui_list_subs);
      event_unsubscribe(ui_list_subs,0x80);
      UiPageDynamicInit(&local_18,0x10,0);
      if (local_18 == (undefined4 *)0x0) {
        return;
      }
      local_18[0x65] = FUN_00419be4;
      *local_18 = *(undefined4 *)(param_1 + (*(byte *)(param_1 + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)local_18 + 5) = 0;
      *(undefined1 *)(local_18 + 1) = 1;
    }
    UiPageCleanEvent(param_1,4);
  }
switchD_004198ec_default:
  return;
}


