extern void dbgv(const char*,unsigned);
/* 0041bd50 FUN_0041bd50 */

/* WARNING: Removing unreachable block (ram,0x0041c2d4) */

void FUN_0041bd50(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  ushort uVar5;
  char *__s1;
  ushort uVar6;
  uint uVar7;
  
  iVar1 = sysparam_get_fun_mask();
  key_init();
  oled_enable();
  oled_init();
  UI_Init(0);
  event_subscriber_init(ui_info_subs,0);
  event_subscribe(ui_info_subs,0x1200,0x26,1,menu_get_speed_info_handle);
  event_subscribe(ui_info_subs,0x1700,0x25,5,menu_get_uwb_info_handle);
  event_subscribe(ui_info_subs,0x1204,0x1d,5,menu_get_angle_info_handle);
  event_subscribe(ui_info_subs,0x1416,0x92,1,menu_get_buff_info_handle);
  event_subscribe(ui_info_subs,0x39a0,0x23,0x10,menu_get_ext_mon_info_handle);
  event_subscribe(ui_info_subs,0x1a07,0x2d,1,menu_cap_info_push_handle);
  event_subscribe(ui_info_subs,0x1a08,0x31,4,menu_cap_rt_info_push_handle);
  event_subscriber_init(ui_list_subs,0);
  event_subscribe(ui_list_subs,0x80,0x29,0x10,0);
  event_unsubscribe(ui_list_subs,0x80);
  event_subscribe(ui_list_subs,0x1203,0x12,1,0);
  event_unsubscribe(ui_list_subs,0x1203);
  event_subscriber_init(atsha204_list_subs,0);
  event_subscribe(atsha204_list_subs,0x1408,0x12,2,atsha204a_get_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x1409,0x31,2,atsha204a_set_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140a,0x12,2,atsha204a_get_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140b,0x112,2,atsha204a_set_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140c,0x12,2,atsha204a_lock_config_zone_handle);
  event_subscribe(atsha204_list_subs,0x140d,0x12,2,atsha204a_lock_data_zone_handle);
  event_subscribe(atsha204_list_subs,0x140f,0x12,2,atsha204a_check_handle);
  event_subscribe(ui_info_subs,0x1410,0x12,2,gui_current_page_req_handle);
  puVar4 = (undefined4 *)0x0;
  uVar7 = 0;
  uVar6 = 0;
  uVar5 = 0;
  event_subscribe(ui_info_subs,0x1412,0x27,2,gui_set_page_handle);
  do {
    event_msg_process(ui_info_subs);
    event_msg_process(atsha204_list_subs);
    uVar2 = key_read();
    if (uVar2 == 0) {
      DAT_0048b352 = DAT_0048b352 + 1;
      if (2999 < DAT_0048b352) {
        DAT_0048b352 = 0;
        iVar3 = UiPageCheckIsFirst();
        if (iVar3 == 0) {
          UiPageResumeMain();
        }
      }
    }
    else {
      DAT_0048b352 = 0;
      if (puVar4 != (undefined4 *)0x0) {
        if (((uVar2 & 0x1000000) != 0) && ((code *)puVar4[0x67] != (code *)0x0)) {
          (*(code *)puVar4[0x67])(puVar4);
        }
        if (((uVar2 & 0x10000) != 0) && ((code *)puVar4[0x69] != (code *)0x0)) {
          (*(code *)puVar4[0x69])(puVar4);
        }
        if (((uVar2 & 0x100) != 0) && ((code *)puVar4[0x6b] != (code *)0x0)) {
          (*(code *)puVar4[0x6b])(puVar4);
        }
        if (((uVar2 & 1) != 0) && ((code *)puVar4[0x6d] != (code *)0x0)) {
          (*(code *)puVar4[0x6d])(puVar4);
        }
        if (((uVar2 & 0x2000000) != 0) && ((code *)puVar4[0x66] != (code *)0x0)) {
          (*(code *)puVar4[0x66])(puVar4);
        }
        if (((uVar2 & 0x20000) != 0) && ((code *)puVar4[0x68] != (code *)0x0)) {
          (*(code *)puVar4[0x68])(puVar4);
        }
        if (((uVar2 & 0x200) != 0) && ((code *)puVar4[0x6a] != (code *)0x0)) {
          (*(code *)puVar4[0x6a])(puVar4);
        }
        if (((uVar2 & 2) != 0) && ((code *)puVar4[0x6c] != (code *)0x0)) {
          (*(code *)puVar4[0x6c])(puVar4);
        }
      }
      uVar6 = 0;
    }
    uVar5 = uVar5 + 1;
    if ((9 < uVar5) && (DAT_0048b351 == '\0')) {
      puVar4 = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)puVar4);
      if (puVar4 != (undefined4 *)0x0) {
        iVar3 = sysparam_get_fun_mask();
        if (iVar3 != iVar1) {
          __s1 = (char *)*puVar4;
          iVar1 = iVar3;
          if ((__s1 != (char *)0x0) &&
             ((iVar3 = strncmp(__s1,"DebugOptionPage",0x10), iVar3 != 0 ||
              (iVar3 = strncmp(__s1,"MainPage",9), iVar3 != 0)))) {
            UiPageSetEvent(puVar4,1);
          }
        }
        dbgv("gui_cb65",(unsigned)puVar4[0x65]);
        (*(code *)puVar4[0x65])(puVar4);
      }
      uVar5 = 0;
    }
    uVar6 = uVar6 + 1;
    if (999 < uVar6) {
      iVar3 = atsha204a_watchdog();
      if (iVar3 == 0) {
        uVar7 = 0;
        uVar6 = 0;
      }
      else {
        uVar7 = uVar7 + 1 & 0xffff;
        uVar5 = 0;
        if (1 < uVar7) {
          puVar4 = (undefined4 *)UiPageGetCurrent();
      dbgv("gui_p4",(unsigned)puVar4);
          if (puVar4 == (undefined4 *)0x0) {
            uVar5 = 0;
          }
          else if (uVar7 % 10 == 0) {
            oled_clear(DAT_0048b350);
            oled_refresh();
            DAT_0048b350 = DAT_0048b350 == '\0';
          }
        }
      }
    }
    sleepms(10);
  } while( true );
}


