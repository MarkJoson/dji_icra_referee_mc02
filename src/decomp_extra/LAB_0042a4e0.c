/* LAB_0042a4e0 */

void rm_autotest_thread(void)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  undefined1 auStack_18 [8];
  
  event_subscriber_init(&g_autotest_event_subscriber,0);
  event_subscribe(&g_autotest_event_subscriber,0xe1,0x75,6,req_get_obse_item_info);
  event_subscribe(&g_autotest_event_subscriber,0xe3,0x75,6,req_get_case_item_info);
  event_subscribe(&g_autotest_event_subscriber,0xe5,0x75,6,req_get_group_info);
  event_subscribe(&g_autotest_event_subscriber,0xe7,0x75,6,req_get_module_info);
  event_subscribe(&g_autotest_event_subscriber,0xe9,0x75,6,req_get_modules_num);
  event_subscribe(&g_autotest_event_subscriber,0xeb,0x75,6,req_enter_exit_autotest_mode);
  event_subscribe(&g_autotest_event_subscriber,0xed,0x75,6,set_module_obse_send_frequency);
  event_subscribe(&g_autotest_event_subscriber,0xef,0x75,6,set_case_data);
  event_subscribe(&g_autotest_event_subscriber,0x30,0x12,2,&LAB_0042a704);
  sVar3 = 5;
  add_case_autotest_temp_case();
  bVar2 = true;
  add_case_autotest_link_test_case();
  add_case_autotest_attr_id_type();
  check_auto_test_system();
  get_systemtime(1,auStack_18);
  do {
    event_msg_process(&g_autotest_event_subscriber);
    bVar1 = sVar3 == 0;
    sVar3 = sVar3 + -1;
    if (bVar1) {
      sVar3 = 5;
      case_autotest_temp_loop();
      case_autotest_link_test_loop();
      case_autotest_attr_id_type_loop();
    }
    if (!bVar2) {
      send_autotest_observables();
    }
    bVar2 = !bVar2;
    sleepms_until(1,auStack_18,10);
  } while( true );
}


