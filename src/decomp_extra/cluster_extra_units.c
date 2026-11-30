/* Cluster: extra_units
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN LAB_004121a0 BYTES=423 SHA256=0dd461f5cb992a624224d4ad59eb144812986de13cceee4ed21c66057672c6ca ===== */
/* LAB_004121a0 */

void module_state_poll_thread(void)

{
  short sVar1;
  undefined1 auStack_28 [24];
  undefined1 auStack_10 [8];
  
  sVar1 = 2;
  do {
    if (sVar1 == 0) {
      auStack_10[0] = 0;
      sVar1 = 2;
      protocol_sendcfg_receiver(auStack_28,0xff,7,0x1f);
      protocol_send_v0(auStack_28,0x1500,auStack_10,1);
    }
    else {
      sVar1 = sVar1 + -1;
    }
    sleepms(100);
  } while( true );
}



/* ===== UNIT END LAB_004121a0 ===== */
/* ===== UNIT BEGIN LAB_00412200 BYTES=1236 SHA256=ee8a79e0af14f0f177b2e789c85a8e26a58e673ecb104641eba1b7f5e7ab1cfc ===== */
/* LAB_00412200 */

void app_main_loop(void)

{
  bool bVar1;
  bool bVar2;
  undefined4 uVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  undefined1 auStack_40 [24];
  undefined1 auStack_28 [12];
  
  IR_init();
  sVar7 = 10;
  WIFI_Init();
  sVar6 = 10;
  uVar3 = sysparam_get_ntp_ip();
  ntp_init(uVar3,0);
  sVar5 = 0x14;
  bVar2 = false;
  coredump_init();
  do {
    if (sVar5 == 10) {
      sVar5 = 9;
      wifi_update_state_pre();
    }
    else {
      if (sVar5 == 0) {
        WIFI_UpdateConnStat();
        iVar4 = WIFI_UpdateConnStat();
        sVar5 = 0x13;
        if (iVar4 != -2) goto LAB_00412298;
        sVar5 = 0xb;
      }
      sVar5 = sVar5 + -1;
    }
LAB_00412298:
    if (sVar6 == 0) {
      sVar6 = 10;
      usb_loop_handler();
    }
    else {
      sVar6 = sVar6 + -1;
    }
    bVar1 = sVar7 == 0;
    sVar7 = sVar7 + -1;
    if (bVar1) {
      sVar7 = 10;
      auStack_28[0] = GameState_GetProgress();
      protocol_sendcfg_receiver(auStack_40,0xff,7,0x1f);
      protocol_send_v0(auStack_40,0x2e,auStack_28,1);
    }
    sleepms(100);
    if (bVar2) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
      IR_UpdateData();
      IR_GetCode();
    }
  } while( true );
}



/* ===== UNIT END LAB_00412200 ===== */
/* ===== UNIT BEGIN LAB_00412d00 BYTES=407 SHA256=6fc508aaa9e5ae127b343b5e974f1f2d02f765591957b3f1b4deb8b2edd2e06d ===== */
/* LAB_00412d00 */

void speed_mon_angle_info_handle(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&g_game_chassis_pose_x)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  (&g_game_chassis_pose_y)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x13);
  (&g_game_chassis_pose_theta)[uVar1 * 3] = *(undefined4 *)(param_2 + 0x17);
  return;
}



/* ===== UNIT END LAB_00412d00 ===== */
/* ===== UNIT BEGIN LAB_00412d5c BYTES=143 SHA256=138310f8a3a95c5ed32e8dd151c561ea6517e7fb50ea736cdb0738ed81d8e25f ===== */
/* LAB_00412d5c */

void lurk_state_set_handle(undefined4 param_1,int param_2)

{
  lurk_state = *(undefined1 *)(param_2 + 0xf);
  return;
}



/* ===== UNIT END LAB_00412d5c ===== */
/* ===== UNIT BEGIN LAB_00412de8 BYTES=128 SHA256=b27aa707e3f03ddda6a6f733c8496d910e8072ce7d047c2b4e8f570c58f99a80 ===== */
/* LAB_00412de8 */

void game_state_attacked_42mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x200000);
  return;
}



/* ===== UNIT END LAB_00412de8 ===== */
/* ===== UNIT BEGIN LAB_00412df0 BYTES=128 SHA256=1611283fefb3f9c45091f08e65b94801b1e66216e51f3a1ea381497fa5f4dc6b ===== */
/* LAB_00412df0 */

void game_state_attacked_17mm_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x100000);
  return;
}



/* ===== UNIT END LAB_00412df0 ===== */
/* ===== UNIT BEGIN LAB_00412df8 BYTES=125 SHA256=083493f29cc8e6bd9c3d71c8d5ad7e3edd8ab2f34ba878209cc59c3d2a27bbd0 ===== */
/* LAB_00412df8 */

void game_state_find_robot_timeout_cb(void)

{
  GameState_ClearLightEffectBits(0x400000);
  return;
}



/* ===== UNIT END LAB_00412df8 ===== */
/* ===== UNIT BEGIN LAB_00412e00 BYTES=106 SHA256=6bd89eec8888702a93183c66de02f858d1586d60eff989e30db37867ab91e474 ===== */
/* LAB_00412e00 */

void power_mgr_shooter_off_timeout_cb(void)

{
  power_mgr_config(2,2);
  return;
}



/* ===== UNIT END LAB_00412e00 ===== */
/* ===== UNIT BEGIN LAB_00412e0c BYTES=105 SHA256=c6ec9c8ec04243c618b316b6ed76d065308a8ba8381b5430808e791e0367296d ===== */
/* LAB_00412e0c */

void power_mgr_gimbal_off_timeout_cb(void)

{
  power_mgr_config(1,2);
  return;
}



/* ===== UNIT END LAB_00412e0c ===== */
/* ===== UNIT BEGIN LAB_00412e18 BYTES=106 SHA256=fce1270fbe2888990af5a2d499752094126871cff87af42228285de90456d00b ===== */
/* LAB_00412e18 */

void power_mgr_chassis_off_timeout_cb(void)

{
  power_mgr_config(0,2);
  return;
}



/* ===== UNIT END LAB_00412e18 ===== */
/* ===== UNIT BEGIN LAB_00412e24 BYTES=3022 SHA256=a7ab9427f049e2d48aacc9627826551014b757d2952b54b449de7b478cffa6f2 ===== */
/* LAB_00412e24 */

void game_control_robot_handle(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  
  uVar3 = *(ushort *)(param_2 + 0xf);
  *(char *)(param_2 + 0xf) = (char)uVar3;
  uVar4 = *(ushort *)(param_2 + 0x11);
  uVar9 = (uint)(uVar4 >> 8) | (uVar4 & 0xff) << 8;
  *(char *)(param_2 + 0x10) = (char)(uVar3 >> 8);
  *(char *)(param_2 + 0x11) = (char)uVar4;
  *(char *)(param_2 + 0x12) = (char)(uVar4 >> 8);
  switch(uVar3 >> 8 | uVar3 << 8) {
  case 1:
    if (uVar9 * 1000 == 0) {
      GameState_ClearLightEffectBits();
      return;
    }
    GameState_SetLightEffectBits(0x400000);
    stimer_set_period_ms(g_game_find_robot_timer,uVar9 * 1000);
    uVar6 = g_game_find_robot_timer;
    goto LAB_00412f40;
  case 2:
    uVar6 = 0;
    if (uVar9 != 0) {
      uVar6 = 0;
      uVar8 = 1;
      if (uVar9 != 0xffff) {
        power_mgr_config(0,1);
        stimer_set_period_ms(g_game_chassis_power_off_timer,uVar9);
        uVar6 = g_game_chassis_power_off_timer;
        goto LAB_00412f40;
      }
      goto LAB_00412f64;
    }
    break;
  case 3:
    if (uVar9 != 0) {
      uVar6 = 1;
      uVar8 = 1;
      if (uVar9 == 0xffff) goto LAB_00412f64;
      power_mgr_config(1,1);
      stimer_set_period_ms(g_game_gimbal_power_off_timer,uVar9);
      uVar6 = g_game_gimbal_power_off_timer;
      goto LAB_00412f40;
    }
    uVar6 = 1;
    break;
  case 4:
    uVar6 = 2;
    if (uVar9 != 0) {
      uVar6 = 2;
      uVar8 = 1;
      if (uVar9 == 0xffff) goto LAB_00412f64;
      power_mgr_config(2,1);
      stimer_set_period_ms(g_game_shooter_power_off_timer,uVar9);
      uVar6 = g_game_shooter_power_off_timer;
      goto LAB_00412f40;
    }
    break;
  case 5:
    GameState_SetLightEffectBits(0x1000000);
    light_manager_set_revive_progress(*(undefined2 *)(param_2 + 0x11));
    return;
  case 6:
    enter_kick_out_mode();
    GameState_SetLightEffectBits(0x2000000);
    if (uVar9 == 0xffff) {
      return;
    }
    stimer_set_period_ms(g_game_kick_out_timer,uVar9 * 1000);
    uVar6 = g_game_kick_out_timer;
LAB_00412f40:
    stimer_reset(uVar6);
    return;
  case 7:
    if (uVar9 == 0) {
      iVar5 = RobotCfgTab_GetPowerLimit();
      uVar1 = *(undefined1 *)(iVar5 + 2);
      uVar2 = *(undefined1 *)(iVar5 + 3);
    }
    else {
      iVar5 = RobotCfgTab_GetPowerLimit();
      uVar1 = *(undefined1 *)(iVar5 + 4);
      uVar2 = *(undefined1 *)(iVar5 + 5);
    }
    uVar6 = __floatsisf((int)CONCAT11(uVar1,uVar2));
    PowerSetL2PowerBuffer(uVar6);
    return;
  case 8:
    uVar7 = sysparam_get_fun_mask();
    if (uVar9 == 0) {
      if ((uVar7 & 8) == 0) goto LAB_004130dc;
    }
    else if ((uVar7 & 8) != 0) goto LAB_004130dc;
    sysparam_set_fun_mask(uVar7 ^ 8);
    sysparam_save();
LAB_004130dc:
    RobotCfgTab_SetValid(0);
    return;
  default:
    return;
  }
  uVar8 = 2;
LAB_00412f64:
  power_mgr_config(uVar6,uVar8);
  return;
}



/* ===== UNIT END LAB_00412e24 ===== */
/* ===== UNIT BEGIN LAB_004131a8 BYTES=207 SHA256=ff1921d929d4e0d0c96ab75e020a16ba28f878c113c4da22fda5a7ebcc4cf8e8 ===== */
/* LAB_004131a8 */

void server_heartbeat_update_handle(undefined4 param_1,int param_2)

{
  if (*(char *)(param_2 + 8) == -0x80) {
    g_game_server_heartbeat_time = get_systemtime_ms(1);
  }
  return;
}



/* ===== UNIT END LAB_004131a8 ===== */
/* ===== UNIT BEGIN LAB_004148d8 BYTES=793 SHA256=440cace60b81a3030909574c01bb7fd4833f7c5750d4b7178d869dd7e19fd460 ===== */
/* LAB_004148d8 */

void rfid_push_forward_handle(undefined4 param_1,int param_2,undefined4 param_3,int_u *param_4)

{
  longlong lVar1;
  void *pvVar2;
  uint uVar3;
  uint uVar4;
  undefined1 auStack_18 [8];
  uint uStack_10;
  uint uStack_c;
  
  pvVar2 = memcpy(auStack_18,(void *)(param_2 + 0xf),8);
  if (param_4 == (int_u *)0x0) {
    uStack_c = 0;
    uStack_10 = 0;
  }
  else {
    lVar1 = (longlong)*param_4 * 1000000 + (longlong)param_4[1];
    uVar4 = (uint)lVar1;
    uVar3 = (uint)((ulonglong)lVar1 >> 0x20);
    uStack_10 = uVar4 * 0x1000000 | uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8;
    uStack_c = uVar3 * 0x1000000 | uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8;
  }
  protocol_send_server(1,0,0,0,0x27,pvVar2,0x10);
  return;
}



/* ===== UNIT END LAB_004148d8 ===== */
/* ===== UNIT BEGIN LAB_004163f0 BYTES=143 SHA256=e3c824d6a4a21605c74db7314bfb938abc967f6cb40de33a1702cc1a68f02e74 ===== */
/* LAB_004163f0 */

void imu_calib_ack_handle(undefined4 param_1,int param_2)

{
  imuCalibAck = *(undefined1 *)(param_2 + 0xf);
  return;
}



/* ===== UNIT END LAB_004163f0 ===== */
/* ===== UNIT BEGIN LAB_00421ce0 BYTES=71 SHA256=bffec3e1e32eb3de50773747b6b956a1c0a35507b991f59b0502423f5e2108a6 ===== */
/* LAB_00421ce0 */

void hp_calc_ignore_rfid_cb(void)

{
  return;
}



/* ===== UNIT END LAB_00421ce0 ===== */
/* ===== UNIT BEGIN LAB_00422220 BYTES=147 SHA256=2b842254236c41ea7de25b683e54657f7083f6fb25751258000f054c4b78f490 ===== */
/* LAB_00422220 */

void light_manager_shooter_heat_timer0_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffd;
  return;
}



/* ===== UNIT END LAB_00422220 ===== */
/* ===== UNIT BEGIN LAB_00422238 BYTES=147 SHA256=a8faa3c1baf66c7de259592a67df4bbecee32cd876be708f254b6d51e0f5bff6 ===== */
/* LAB_00422238 */

void light_manager_shooter_heat_timer1_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfff7;
  return;
}



/* ===== UNIT END LAB_00422238 ===== */
/* ===== UNIT BEGIN LAB_00422250 BYTES=147 SHA256=685d1409a02d2de8674e81e8c46ac6f7f7b89a1553a7e656625c0554b8a6ccb1 ===== */
/* LAB_00422250 */

void light_manager_shooter_heat_timer2_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
  return;
}



/* ===== UNIT END LAB_00422250 ===== */
/* ===== UNIT BEGIN LAB_00425db8 BYTES=142 SHA256=0ed21fe795250af51a50842af07a57c1e4e5b380ccb3b9e7f999acef3b438e41 ===== */
/* LAB_00425db8 */

void module_mon_update_vtm_tab_cb(undefined4 param_1,int param_2)

{
  robot_vtm_tab_update(param_2 + 0xf);
  return;
}



/* ===== UNIT END LAB_00425db8 ===== */
/* ===== UNIT BEGIN LAB_00425dc0 BYTES=172 SHA256=62098fd46d06ca74ddc5869a0be6bddc6154933e6a86558505a612ce314bebfd ===== */
/* LAB_00425dc0 */

void module_mon_set_mark_timestamp_cb(undefined4 param_1,int param_2)

{
  sysparam_set_mark_timestamp(param_2 + 0xf);
  sysparam_save();
  return;
}



/* ===== UNIT END LAB_00425dc0 ===== */
/* ===== UNIT BEGIN LAB_00427b7c BYTES=1775 SHA256=48c33db8d353351fac2378c55c009308ea1ad8e78987f9565af92707b2b96de4 ===== */
/* LAB_00427b7c */

void ir_cmd_cb(undefined4 param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  light_manager_ir_recv_handler();
  switch(*param_2) {
  case 1:
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    uVar2 = 1;
    goto LAB_00427c0c;
  case 2:
    iVar1 = RobotState_GetArea();
    uVar2 = 2;
    if (iVar1 != 2) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(2);
    uVar2 = 2;
    break;
  case 3:
    iVar1 = RobotState_GetArea();
    uVar2 = 3;
    if (iVar1 != 3) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(3);
    uVar2 = 3;
    break;
  case 4:
    iVar1 = RobotState_GetArea();
    uVar2 = 4;
    if (iVar1 != 4) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(4);
    uVar2 = 4;
    break;
  case 5:
    iVar1 = RobotState_GetArea();
    uVar2 = 5;
    if (iVar1 != 5) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(5);
    uVar2 = 5;
    break;
  case 6:
    iVar1 = RobotState_GetArea();
    uVar2 = 7;
    if (iVar1 != 7) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(7);
    uVar2 = 7;
    break;
  case 7:
    enter_offline_mode();
    return;
  case 8:
    uVar2 = 0;
    goto LAB_00427d4c;
  case 9:
    uVar2 = GameState_GetMaxHP();
LAB_00427d4c:
    GameState_SetCurHP(uVar2);
    return;
  case 10:
    iVar1 = RobotState_GetArea();
    uVar2 = 6;
    if (iVar1 != 6) goto LAB_00427c0c;
    iVar1 = RobotState_GetWorkMode(6);
    uVar2 = 6;
    break;
  case 0xb:
    developer_option_cmd(1);
    return;
  default:
    goto switchD_00427bbc_default;
  }
  if (iVar1 != 1) {
switchD_00427bbc_default:
    return;
  }
LAB_00427c0c:
  prepare_work_mode(uVar2);
  return;
}



/* ===== UNIT END LAB_00427b7c ===== */
/* ===== UNIT BEGIN LAB_00427e90 BYTES=108 SHA256=a3bcb27ac9a59ff63d0dd36185a6b597f04ed4939aca0f9e16862263b5372229 ===== */
/* LAB_00427e90 */

void server_if_timer_cb(void)

{
  g_com_server_if_fd = g_com_svrsock_fd;
  return;
}



/* ===== UNIT END LAB_00427e90 ===== */
/* ===== UNIT BEGIN LAB_0042a4a0 BYTES=81 SHA256=388d96b68135ba5b48c59bdf62698cc8ec8731dc78330ae5034d0775942066af ===== */
/* LAB_0042a4a0 */

void set_case_data(void)

{
  set_case_data();
  return;
}



/* ===== UNIT END LAB_0042a4a0 ===== */
/* ===== UNIT BEGIN LAB_0042a4a8 BYTES=115 SHA256=71fa6aa1dcfa75f78fd759917e60a27508a7a0ad8954c8b61ed5fcde0aeab7a3 ===== */
/* LAB_0042a4a8 */

void set_module_obse_send_frequency(void)

{
  set_module_obse_send_frequency();
  return;
}



/* ===== UNIT END LAB_0042a4a8 ===== */
/* ===== UNIT BEGIN LAB_0042a4b0 BYTES=111 SHA256=e3f4b28890fffb1ed4cb4a98d6f53e98d822640fd2233a787ae526df3781829d ===== */
/* LAB_0042a4b0 */

void req_enter_exit_autotest_mode(void)

{
  req_enter_exit_autotest_mode();
  return;
}



/* ===== UNIT END LAB_0042a4b0 ===== */
/* ===== UNIT BEGIN LAB_0042a4b8 BYTES=93 SHA256=5aab711268d36329c5c5e9c5d0b42249b5c706e1fcd6bd246297a29f4835b776 ===== */
/* LAB_0042a4b8 */

void req_get_modules_num(void)

{
  req_get_modules_num();
  return;
}



/* ===== UNIT END LAB_0042a4b8 ===== */
/* ===== UNIT BEGIN LAB_0042a4c0 BYTES=93 SHA256=922b4129b40f863603c3019123d2d6ed24f04805eb9681d2aacfadfb3a7037e6 ===== */
/* LAB_0042a4c0 */

void req_get_module_info(void)

{
  req_get_module_info();
  return;
}



/* ===== UNIT END LAB_0042a4c0 ===== */
/* ===== UNIT BEGIN LAB_0042a4c8 BYTES=91 SHA256=de648be519f7a872a9ce2e8ee7d53a0bbc32390ee74b6edc6a22e16c3d889902 ===== */
/* LAB_0042a4c8 */

void req_get_group_info(void)

{
  req_get_group_info();
  return;
}



/* ===== UNIT END LAB_0042a4c8 ===== */
/* ===== UNIT BEGIN LAB_0042a4d0 BYTES=99 SHA256=046fcebc2151df6286df3bf02ba4cde5fc4e5e8d1001e8e283dd88751591c7b4 ===== */
/* LAB_0042a4d0 */

void req_get_case_item_info(void)

{
  req_get_case_item_info();
  return;
}



/* ===== UNIT END LAB_0042a4d0 ===== */
/* ===== UNIT BEGIN LAB_0042a4d8 BYTES=99 SHA256=e1c92c286754bf718d0481e76d290fdab8ee02c98f95d4504ae7b4710d907b93 ===== */
/* LAB_0042a4d8 */

void req_get_obse_item_info(void)

{
  req_get_obse_item_info();
  return;
}



/* ===== UNIT END LAB_0042a4d8 ===== */
/* ===== UNIT BEGIN LAB_0042a4e0 BYTES=1521 SHA256=d0e3e24a55687b1a808dcc884e79ebf8c1d698fd263d84aaa08ea4b03476bcb4 ===== */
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



/* ===== UNIT END LAB_0042a4e0 ===== */
/* ===== UNIT BEGIN LAB_0042a704 BYTES=153 SHA256=6403caa6bfa0e76ac1222f06ce1dacaf4156c746c4737050540834355ff29b20 ===== */
/* LAB_0042a704 */

void rm_autotest_set_forword_cb(undefined4 param_1,int param_2)

{
  set_forword_mode(*(undefined1 *)(param_2 + 0xf));
  return;
}



/* ===== UNIT END LAB_0042a704 ===== */
/* ===== UNIT BEGIN LAB_0042b8b0 BYTES=439 SHA256=10a9c1052ee547d519144bb6538e01dabadbdddf43e57c5c67d3af7d75134ece ===== */
/* LAB_0042b8b0 */

void ui_shoot_data_store_cb(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_2 + 9) & 0x1f;
  if (uVar1 < 3) {
    (&g_angle_info_angle0_tab)[uVar1 * 3] = *(undefined4 *)(param_2 + 0xf);
  }
  *(undefined4 *)(&g_angle_info_angle1_tab + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0x13);
  *(undefined4 *)(&g_angle_info_angle2_tab + uVar1 * 0xc) = *(undefined4 *)(param_2 + 0xf);
  return;
}



/* ===== UNIT END LAB_0042b8b0 ===== */
/* ===== UNIT BEGIN LAB_0043dd20 BYTES=144 SHA256=a7dbadb33e4c6aacf95d740715fbd9e79cc777d0affd52250d032f9195ea6efd ===== */
/* LAB_0043dd20 */

void pro_cmd_publish_0x1419(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1419,param_1,0x50);
  return;
}



/* ===== UNIT END LAB_0043dd20 ===== */
/* ===== UNIT BEGIN LAB_0043dd34 BYTES=144 SHA256=bd12e175daf6bb8f2cf1255dd7e9e4f15baf8e99557c3ddc4b5e5bf6f39b80a5 ===== */
/* LAB_0043dd34 */

void pro_cmd_publish_0xffff(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0xffff,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043dd34 ===== */
/* ===== UNIT BEGIN LAB_0043dd48 BYTES=144 SHA256=a20ab48aee684fe657a4d07bdad98048f111ddfa31c4dab1f9c05ca19bdbc02c ===== */
/* LAB_0043dd48 */

void pro_cmd_publish_0x1418(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1418,param_1,0xa1);
  return;
}



/* ===== UNIT END LAB_0043dd48 ===== */
/* ===== UNIT BEGIN LAB_0043dd5c BYTES=144 SHA256=068795b80c88ae519fbd1262ebf54423371f06edfcaf9561152d5c25cdd20ce5 ===== */
/* LAB_0043dd5c */

void pro_cmd_publish_0x0037(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0037,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043dd5c ===== */
/* ===== UNIT BEGIN LAB_0043dd70 BYTES=144 SHA256=11b8eb69acfcbe1a800d0bc4a36aae0190dd369483e6786551fd31d81a01b741 ===== */
/* LAB_0043dd70 */

void pro_cmd_publish_0x1a08(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1a08,param_1,0x31);
  return;
}



/* ===== UNIT END LAB_0043dd70 ===== */
/* ===== UNIT BEGIN LAB_0043dd84 BYTES=144 SHA256=6a63d4742d8359aef9858323f0bc3109d9ed05f2637fb83094c50b252d212bbd ===== */
/* LAB_0043dd84 */

void pro_cmd_publish_0x1a07(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1a07,param_1,0x2d);
  return;
}



/* ===== UNIT END LAB_0043dd84 ===== */
/* ===== UNIT BEGIN LAB_0043dd98 BYTES=144 SHA256=8da2fa03c116611bf52242bd7be7189c3a2e3ad1209b18b38225239875a67569 ===== */
/* LAB_0043dd98 */

void pro_cmd_publish_0x39a0(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x39a0,param_1,0x23);
  return;
}



/* ===== UNIT END LAB_0043dd98 ===== */
/* ===== UNIT BEGIN LAB_0043ddac BYTES=144 SHA256=40e0ae7e0fc4f32e244a75003063c154e6103948971759d029908dce2e335ecf ===== */
/* LAB_0043ddac */

void pro_cmd_publish_0x0032(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0032,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043ddac ===== */
/* ===== UNIT BEGIN LAB_0043ddc0 BYTES=144 SHA256=98f4c3ce658f2db505293166560d9f03ffb99a36b7e63ec434cf8513fdcf7f3d ===== */
/* LAB_0043ddc0 */

void pro_cmd_publish_0x0031(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0031,param_1,0x26);
  return;
}



/* ===== UNIT END LAB_0043ddc0 ===== */
/* ===== UNIT BEGIN LAB_0043ddd4 BYTES=144 SHA256=d7a5eee35dd1ed59fc7ccc9ba6370506f0ae89d84c4ddbfa2ab8663bf7e75017 ===== */
/* LAB_0043ddd4 */

void pro_cmd_publish_0x1019(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1019,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043ddd4 ===== */
/* ===== UNIT BEGIN LAB_0043dde8 BYTES=144 SHA256=1501ad5c7e3b856a2e20797b9e28dda73f241cb3d213c1ccbf73fe5efcb8cc34 ===== */
/* LAB_0043dde8 */

void pro_cmd_publish_0x1018(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1018,param_1,0x1d);
  return;
}



/* ===== UNIT END LAB_0043dde8 ===== */
/* ===== UNIT BEGIN LAB_0043ddfc BYTES=145 SHA256=dbbb7b06b2c8c748c599521c435639b5148beb5c39ba34c43e32f3916c4b549f ===== */
/* LAB_0043ddfc */

void pro_cmd_publish_0x002f(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x002f,param_1,0x111);
  return;
}



/* ===== UNIT END LAB_0043ddfc ===== */
/* ===== UNIT BEGIN LAB_0043de10 BYTES=144 SHA256=78f4282f92875e10076001f36d4abebff7c919ed04cd0e2d5b5fe740a3b11c44 ===== */
/* LAB_0043de10 */

void pro_cmd_publish_0x1807(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1807,param_1,0x22);
  return;
}



/* ===== UNIT END LAB_0043de10 ===== */
/* ===== UNIT BEGIN LAB_0043de24 BYTES=144 SHA256=1818e943f1d8b98e0d97a11e33c2dcb870239950ee50727088a140ef1b5d3f03 ===== */
/* LAB_0043de24 */

void pro_cmd_publish_0x1010(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1010,param_1,0x1d);
  return;
}



/* ===== UNIT END LAB_0043de24 ===== */
/* ===== UNIT BEGIN LAB_0043de38 BYTES=144 SHA256=2b33f2344a143ce4200c299677f38681862edd5e979939d18c00848bbd99e648 ===== */
/* LAB_0043de38 */

void pro_cmd_publish_0x1416(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1416,param_1,0x92);
  return;
}



/* ===== UNIT END LAB_0043de38 ===== */
/* ===== UNIT BEGIN LAB_0043de4c BYTES=144 SHA256=fbd658bc1b15d95f51f95ee1573763a330584e819c0b5e3c6db3b91ecf1d1790 ===== */
/* LAB_0043de4c */

void pro_cmd_publish_0x1414(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1414,param_1,0x3d);
  return;
}



/* ===== UNIT END LAB_0043de4c ===== */
/* ===== UNIT BEGIN LAB_0043de60 BYTES=144 SHA256=60f68ab5606b95206bdf26c074f4929f7f83061fb7f16e3cdf743ca39799565c ===== */
/* LAB_0043de60 */

void pro_cmd_publish_0x1413(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1413,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043de60 ===== */
/* ===== UNIT BEGIN LAB_0043de74 BYTES=144 SHA256=b16b30bca5f022d5ba44254656d777f403924e5efc70b391134d5a354e6a8ae4 ===== */
/* LAB_0043de74 */

void pro_cmd_publish_0x1412(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1412,param_1,0x27);
  return;
}



/* ===== UNIT END LAB_0043de74 ===== */
/* ===== UNIT BEGIN LAB_0043de88 BYTES=144 SHA256=15b14fb2f92031b74dbec636d619863e19b6b2907b87bf5eb4d37ffce7d71d79 ===== */
/* LAB_0043de88 */

void pro_cmd_publish_0x1410(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1410,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043de88 ===== */
/* ===== UNIT BEGIN LAB_0043de9c BYTES=144 SHA256=3c31f46cb189afd8eedc10276b36ec8d016ee01f49da6e9cfeba2cb78a7c32ea ===== */
/* LAB_0043de9c */

void pro_cmd_publish_0x140e(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140e,param_1,0x21);
  return;
}



/* ===== UNIT END LAB_0043de9c ===== */
/* ===== UNIT BEGIN LAB_0043deb0 BYTES=144 SHA256=6fae0fd5034dcaed1c3f9a3e2812d05b01f9d0ebba4f7922cfc83ec50f1006dc ===== */
/* LAB_0043deb0 */

void pro_cmd_publish_0x140f(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140f,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043deb0 ===== */
/* ===== UNIT BEGIN LAB_0043dec4 BYTES=144 SHA256=192a2d25cd779c2acefc948aefd9d753bb7651ea09b7e2a643974d066040fc97 ===== */
/* LAB_0043dec4 */

void pro_cmd_publish_0x140d(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140d,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043dec4 ===== */
/* ===== UNIT BEGIN LAB_0043ded8 BYTES=144 SHA256=f39201e70ec14a923a90572dc6de6559e47eecd52b827453473eab4cb22f2f3e ===== */
/* LAB_0043ded8 */

void pro_cmd_publish_0x140c(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140c,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043ded8 ===== */
/* ===== UNIT BEGIN LAB_0043deec BYTES=145 SHA256=c3cdb771c9b8434a2b9cc3c63ffe2a90fb1c501c7d5cf3a4b7437ce86cef5fca ===== */
/* LAB_0043deec */

void pro_cmd_publish_0x140b(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140b,param_1,0x112);
  return;
}



/* ===== UNIT END LAB_0043deec ===== */
/* ===== UNIT BEGIN LAB_0043df00 BYTES=144 SHA256=593a19617ce61614ceeb6adced4ddac6dad43235e6f5a975f1b006c53e5920da ===== */
/* LAB_0043df00 */

void pro_cmd_publish_0x140a(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x140a,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043df00 ===== */
/* ===== UNIT BEGIN LAB_0043df14 BYTES=144 SHA256=c4ac893045fc29a60a920242848ce19acf9fe31b6f1230a8637404acb4576ad5 ===== */
/* LAB_0043df14 */

void pro_cmd_publish_0x1409(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1409,param_1,0x31);
  return;
}



/* ===== UNIT END LAB_0043df14 ===== */
/* ===== UNIT BEGIN LAB_0043df28 BYTES=144 SHA256=e5f57244400c49dbfc89844ab4bc9dbbe6e2f4f7beac3f5156aad83101f27f02 ===== */
/* LAB_0043df28 */

void pro_cmd_publish_0x1408(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1408,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043df28 ===== */
/* ===== UNIT BEGIN LAB_0043df3c BYTES=144 SHA256=1719cf47df6db4af0bf517a4bb4abe4e349a35bd400a0cb3d7493d186c5fc9bd ===== */
/* LAB_0043df3c */

void pro_cmd_publish_0x1407(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1407,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043df3c ===== */
/* ===== UNIT BEGIN LAB_0043df50 BYTES=144 SHA256=7188b7605e98fbca0a9be194a0687f523f55468e2d933dfd4962e50673c806c2 ===== */
/* LAB_0043df50 */

void pro_cmd_publish_0x1406(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1406,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043df50 ===== */
/* ===== UNIT BEGIN LAB_0043df64 BYTES=144 SHA256=431ed0697e127be4da3b13afd5a2a88737e97371b7518479eb71e9fe56ba96cf ===== */
/* LAB_0043df64 */

void pro_cmd_publish_0x1404(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1404,param_1,0x17);
  return;
}



/* ===== UNIT END LAB_0043df64 ===== */
/* ===== UNIT BEGIN LAB_0043df78 BYTES=144 SHA256=330b034c1128dba8f41ba9de7ee7914d0ee08aa514e24dc1ecaf5faf44b69528 ===== */
/* LAB_0043df78 */

void pro_cmd_publish_0x1401(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1401,param_1,0x17);
  return;
}



/* ===== UNIT END LAB_0043df78 ===== */
/* ===== UNIT BEGIN LAB_0043df8c BYTES=144 SHA256=2102633635ad026fab2b436ab4b0a09c4c6ddb7a35db0281ca8b621ab4d44866 ===== */
/* LAB_0043df8c */

void pro_cmd_publish_0x0102(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0102,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043df8c ===== */
/* ===== UNIT BEGIN LAB_0043dfa0 BYTES=144 SHA256=420f8d66dbc3523e3c1f32b93bb7fe5f62bec7a2a48ef3586c0d64d3dd2e4803 ===== */
/* LAB_0043dfa0 */

void pro_cmd_publish_0x0101(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0101,param_1,0x1f);
  return;
}



/* ===== UNIT END LAB_0043dfa0 ===== */
/* ===== UNIT BEGIN LAB_0043dfb4 BYTES=145 SHA256=61e8ab079b9a58aed05c2da33b3b4dd28d182f68678bbee1ac6e7acd2ae6e255 ===== */
/* LAB_0043dfb4 */

void pro_cmd_publish_0x0100(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0100,param_1,0x200);
  return;
}



/* ===== UNIT END LAB_0043dfb4 ===== */
/* ===== UNIT BEGIN LAB_0043dfc8 BYTES=145 SHA256=86663ddfcc31e30545ad0d00f9e98867fd725ee46fa89d37b722966c8894c368 ===== */
/* LAB_0043dfc8 */

void pro_cmd_publish_0x0099(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0099,param_1,0x200);
  return;
}



/* ===== UNIT END LAB_0043dfc8 ===== */
/* ===== UNIT BEGIN LAB_0043dfdc BYTES=145 SHA256=46c760736cfe0488ec89a49b83c22b8126ab156538c6e061049daeac59455b26 ===== */
/* LAB_0043dfdc */

void pro_cmd_publish_0x0092(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0092,param_1,0x200);
  return;
}



/* ===== UNIT END LAB_0043dfdc ===== */
/* ===== UNIT BEGIN LAB_0043dff0 BYTES=145 SHA256=ec1bd8700feba659ac2dfe49d37b28c2813c762098426c6663f0c4a4a72075c8 ===== */
/* LAB_0043dff0 */

void pro_cmd_publish_0x0091(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0091,param_1,0x200);
  return;
}



/* ===== UNIT END LAB_0043dff0 ===== */
/* ===== UNIT BEGIN LAB_0043e004 BYTES=144 SHA256=aee92802388ab015430eca7fcd3f93ef13c1368185d751610a3fe28212167596 ===== */
/* LAB_0043e004 */

void pro_cmd_publish_0x1502(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1502,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e004 ===== */
/* ===== UNIT BEGIN LAB_0043e018 BYTES=144 SHA256=5d5052cd28f085497eed776b7d7ae6b4f0adddfc870cda99aa89ac809c6971b6 ===== */
/* LAB_0043e018 */

void pro_cmd_publish_0x0030(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0030,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e018 ===== */
/* ===== UNIT BEGIN LAB_0043e02c BYTES=144 SHA256=861d09e5dd1fdcd32fc07f2bcab25194c82d0cc3c6d14b7f3042a5a95f821db8 ===== */
/* LAB_0043e02c */

void pro_cmd_publish_0x00ef(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00ef,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e02c ===== */
/* ===== UNIT BEGIN LAB_0043e040 BYTES=144 SHA256=9676c27733105a77ca6501a17c80fd22de81b768348835ba64c0d43695c46dfb ===== */
/* LAB_0043e040 */

void pro_cmd_publish_0x00ed(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00ed,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e040 ===== */
/* ===== UNIT BEGIN LAB_0043e054 BYTES=144 SHA256=94db05bd5c76a8c32bbe7bacee0d71fd94d91927f5878eecd8de013a361a1d91 ===== */
/* LAB_0043e054 */

void pro_cmd_publish_0x00eb(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00eb,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e054 ===== */
/* ===== UNIT BEGIN LAB_0043e068 BYTES=144 SHA256=afa03829ffd966fa3a6c4cf0910ab3e81fdd22687c70b55314bd26ed18028c2b ===== */
/* LAB_0043e068 */

void pro_cmd_publish_0x00e9(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00e9,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e068 ===== */
/* ===== UNIT BEGIN LAB_0043e07c BYTES=144 SHA256=15c8947ccfddd1ad3da6c765d155694a7060b7a4c38b9480812a656665d96205 ===== */
/* LAB_0043e07c */

void pro_cmd_publish_0x00e7(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00e7,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e07c ===== */
/* ===== UNIT BEGIN LAB_0043e090 BYTES=144 SHA256=f090075c312a0b9c4b1d200fccc47d5a392b8c26468c9b100a454385f1283c82 ===== */
/* LAB_0043e090 */

void pro_cmd_publish_0x00e5(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00e5,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e090 ===== */
/* ===== UNIT BEGIN LAB_0043e0a4 BYTES=144 SHA256=523f992611e40e858c66367fa6eba16cacd15ec92f1ad65eb397b76a755d8254 ===== */
/* LAB_0043e0a4 */

void pro_cmd_publish_0x00e3(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00e3,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e0a4 ===== */
/* ===== UNIT BEGIN LAB_0043e0b8 BYTES=144 SHA256=465b7cf5bd7d60eb9e4dea2c0b93e79dda2dc1707c7db1a4157987943d6eb3c8 ===== */
/* LAB_0043e0b8 */

void pro_cmd_publish_0x00e1(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x00e1,param_1,0x75);
  return;
}



/* ===== UNIT END LAB_0043e0b8 ===== */
/* ===== UNIT BEGIN LAB_0043e0cc BYTES=144 SHA256=4ea99d970371781206e5e34bb99adda28764a2ce9889d93f09337544820362b7 ===== */
/* LAB_0043e0cc */

void pro_cmd_publish_0x0038(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0038,param_1,0x13);
  return;
}



/* ===== UNIT END LAB_0043e0cc ===== */
/* ===== UNIT BEGIN LAB_0043e0e0 BYTES=144 SHA256=55d0d56f6b1225f54cbb172b19281a13694c7df3bd803d9accce078176398e21 ===== */
/* LAB_0043e0e0 */

void pro_cmd_publish_0x1801(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1801,param_1,0x93);
  return;
}



/* ===== UNIT END LAB_0043e0e0 ===== */
/* ===== UNIT BEGIN LAB_0043e0f4 BYTES=144 SHA256=ddb50a0f8ea407d52f7dfee1d9ff23689c5fcb691c81e422675d34f08aca322a ===== */
/* LAB_0043e0f4 */

void pro_cmd_publish_0x1800(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1800,param_1,0x93);
  return;
}



/* ===== UNIT END LAB_0043e0f4 ===== */
/* ===== UNIT BEGIN LAB_0043e108 BYTES=144 SHA256=b5d0ebd4fe4b00c220e040d8e6175b532e78a1d3740a7ddd5ce6004aebf2219d ===== */
/* LAB_0043e108 */

void pro_cmd_publish_0x002a(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x002a,param_1,0x93);
  return;
}



/* ===== UNIT END LAB_0043e108 ===== */
/* ===== UNIT BEGIN LAB_0043e11c BYTES=144 SHA256=11d851b27d21f14188ea4a4a336cc13aa7e7f493bb0e12c95a24b0ee073e5545 ===== */
/* LAB_0043e11c */

void pro_cmd_publish_0x0028(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0028,param_1,0x93);
  return;
}



/* ===== UNIT END LAB_0043e11c ===== */
/* ===== UNIT BEGIN LAB_0043e130 BYTES=144 SHA256=7f778726d3d58b386c9b7b5288c5a12d54dca4f959912deb47181a5ba8f2e6df ===== */
/* LAB_0043e130 */

void pro_cmd_publish_0x1204(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1204,param_1,0x1d);
  return;
}



/* ===== UNIT END LAB_0043e130 ===== */
/* ===== UNIT BEGIN LAB_0043e144 BYTES=144 SHA256=e6300d59d292d075012f45a1cebfdedd17796c5b013217e926f8b69dc79d4a03 ===== */
/* LAB_0043e144 */

void pro_cmd_publish_0x1203(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1203,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e144 ===== */
/* ===== UNIT BEGIN LAB_0043e158 BYTES=144 SHA256=ff37fe26c0cc5a2b6e040551f48eda3e3b53228110ed00c1613c27eff22949ca ===== */
/* LAB_0043e158 */

void pro_cmd_publish_0x0024(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0024,param_1,0x55);
  return;
}



/* ===== UNIT END LAB_0043e158 ===== */
/* ===== UNIT BEGIN LAB_0043e16c BYTES=144 SHA256=bf70a0edfb8a821a8a6cbbed04825c628f1a856e58c36dfad58d4587601a454a ===== */
/* LAB_0043e16c */

void pro_cmd_publish_0x1200(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1200,param_1,0x26);
  return;
}



/* ===== UNIT END LAB_0043e16c ===== */
/* ===== UNIT BEGIN LAB_0043e180 BYTES=144 SHA256=0ac5632dabba4e86d4272b1a1940cfddaf7e3013430a6532f1c4400b223725e8 ===== */
/* LAB_0043e180 */

void pro_cmd_publish_0x0002(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0002,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043e180 ===== */
/* ===== UNIT BEGIN LAB_0043e194 BYTES=145 SHA256=6afa85c5bee573a140772c7eaedfe7d2cfb48d1b243d0d8b5ea2e45a7cbe36d1 ===== */
/* LAB_0043e194 */

void pro_cmd_publish_0x0023(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0023,param_1,0x15a);
  return;
}



/* ===== UNIT END LAB_0043e194 ===== */
/* ===== UNIT BEGIN LAB_0043e1a8 BYTES=144 SHA256=a8519584a8565e4d3c48e33d58db6829e510338d5d6c9925d0c8b81d2dea1cf7 ===== */
/* LAB_0043e1a8 */

void pro_cmd_publish_0x0021(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0021,param_1,0x15);
  return;
}



/* ===== UNIT END LAB_0043e1a8 ===== */
/* ===== UNIT BEGIN LAB_0043e1bc BYTES=144 SHA256=1a32731ca6ff72177427837abc3cf78117a28a66198f998a55d853bbb49800cc ===== */
/* LAB_0043e1bc */

void pro_cmd_publish_0x1303(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1303,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e1bc ===== */
/* ===== UNIT BEGIN LAB_0043e1d0 BYTES=144 SHA256=43693c88346d1e1279e6224eaf977dd5c5e8e53aa4d3e3ed837cc13b47e1f61e ===== */
/* LAB_0043e1d0 */

void pro_cmd_publish_0x1305(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1305,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e1d0 ===== */
/* ===== UNIT BEGIN LAB_0043e1e4 BYTES=144 SHA256=8e0e5f7340150487e0fe560ecbabcb1d39907a81912907b7bec3fddd6d93ff9f ===== */
/* LAB_0043e1e4 */

void pro_cmd_publish_0x1301(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1301,param_1,0x14);
  return;
}



/* ===== UNIT END LAB_0043e1e4 ===== */
/* ===== UNIT BEGIN LAB_0043e1f8 BYTES=144 SHA256=8e71f237a1f4314a8e2545e573448831c846583580b42b8ef70bbeee9a6d0985 ===== */
/* LAB_0043e1f8 */

void pro_cmd_publish_0x1803(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1803,param_1,0x14);
  return;
}



/* ===== UNIT END LAB_0043e1f8 ===== */
/* ===== UNIT BEGIN LAB_0043e20c BYTES=144 SHA256=ab0e526e0dbe33ed0ba2ca7bd32fa100d379175c5b129503597559e1719e5478 ===== */
/* LAB_0043e20c */

void pro_cmd_publish_0x1805(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1805,param_1,0x41);
  return;
}



/* ===== UNIT END LAB_0043e20c ===== */
/* ===== UNIT BEGIN LAB_0043e220 BYTES=144 SHA256=87b985218f4c70b421d5b2d246122fde03927632f520394a2a8267bbb063d4be ===== */
/* LAB_0043e220 */

void pro_cmd_publish_0x1600(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1600,param_1,0x19);
  return;
}



/* ===== UNIT END LAB_0043e220 ===== */
/* ===== UNIT BEGIN LAB_0043e234 BYTES=144 SHA256=c12c0b9c2491e8a725b716b0b1fba82d0efa0a177f82d5952e6e3448519474b2 ===== */
/* LAB_0043e234 */

void pro_cmd_publish_0x1000(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1000,param_1,0x1a);
  return;
}



/* ===== UNIT END LAB_0043e234 ===== */
/* ===== UNIT BEGIN LAB_0043e248 BYTES=144 SHA256=a8b6bcf055d19b7658869fd3f10eefed743451314d256bf389d74036bcddff59 ===== */
/* LAB_0043e248 */

void pro_cmd_publish_0x1700(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1700,param_1,0x25);
  return;
}



/* ===== UNIT END LAB_0043e248 ===== */
/* ===== UNIT BEGIN LAB_0043e25c BYTES=144 SHA256=b0af9c4b64391a0d0340511dcc1a519079d7ea2410bb875151a486d1873d74cc ===== */
/* LAB_0043e25c */

void pro_cmd_publish_0x1500(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x1500,param_1,0x12);
  return;
}



/* ===== UNIT END LAB_0043e25c ===== */
/* ===== UNIT BEGIN LAB_0043e270 BYTES=144 SHA256=0cc11fc00a8e5f5625a4494d4799e9fa0d9793b15bcb8c8f0dd8180c536db547 ===== */
/* LAB_0043e270 */

void pro_cmd_publish_0x0085(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0085,param_1,0x11);
  return;
}



/* ===== UNIT END LAB_0043e270 ===== */
/* ===== UNIT BEGIN LAB_0043e284 BYTES=144 SHA256=0e3d862ba1f183954f57c89ada546e5cbe929aa5ba873d1a59c3059d3aa0c2e6 ===== */
/* LAB_0043e284 */

void pro_cmd_publish_0x0080(undefined4 param_1)

{
  event_publish(&g_pro_cmd_publisher_0x0080,param_1,0x29);
  return;
}



/* ===== UNIT END LAB_0043e284 ===== */
