/* 00413c08 FUN_00413c08 */

void FUN_00413c08(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 uVar6;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar7;
  undefined8 uVar8;
  unsigned char __pad16[16]; unsigned char __frame[65743];
#define local_f0 (*( ushort * )( __frame + 0 ))
#define local_ee (*( undefined4 * )( __frame + 2 ))
#define local_ea (*( undefined4 * )( __frame + 6 ))
#define local_e6 (*( undefined4 * )( __frame + 10 ))
#define local_e2 (*( undefined4 * )( __frame + 14 ))
#define local_de (*( undefined4 * )( __frame + 18 ))
#define local_da (*( undefined4 * )( __frame + 22 ))
#define local_d6 (*( undefined4 * )( __frame + 26 ))
#define local_d2 (*( undefined4 * )( __frame + 30 ))
#define local_ce (*( undefined1 * )( __frame + 34 ))
#define local_cc (*( uint * )( __frame + 36 ))
#define local_c8 (*( uint * )( __frame + 40 ))
#define local_c4 (*( undefined4 * )( __frame + 44 ))
#define local_c0 (*( undefined1 * )( __frame + 48 ))
#define local_bf (*( undefined1 * )( __frame + 49 ))
#define local_be (*( undefined1 * )( __frame + 50 ))
#define local_bd (*( undefined1 * )( __frame + 51 ))
#define local_bc (*( undefined1 * )( __frame + 52 ))
#define local_bb (*( undefined1 * )( __frame + 53 ))
#define local_ba (*( undefined1 * )( __frame + 54 ))
#define local_b9 (*( undefined1 * )( __frame + 55 ))
#define local_b8 (*( undefined1 * )( __frame + 56 ))
#define local_b7 (*( undefined1 * )( __frame + 57 ))
#define local_b6 (*( undefined1 * )( __frame + 58 ))
#define local_b5 (*( undefined1 * )( __frame + 59 ))
#define local_b4 (*( undefined1 * )( __frame + 60 ))
#define local_b3 (*( undefined1 * )( __frame + 61 ))
#define local_b2 (*( undefined1 * )( __frame + 62 ))
#define local_b1 (*( undefined1 * )( __frame + 63 ))
#define local_b0 (*( undefined1 * )( __frame + 64 ))
#define local_af (*( undefined1 * )( __frame + 65 ))
#define local_ae (*( undefined1 * )( __frame + 66 ))
#define local_ad (*( undefined1 * )( __frame + 67 ))
#define local_ac (*( undefined1 * )( __frame + 68 ))
#define local_a7 (*( undefined1 * )( __frame + 73 ))
#define local_a6 (*( undefined1 * )( __frame + 74 ))
#define local_a5 (*( undefined1 * )( __frame + 75 ))
#define local_a4 (*( undefined1 * )( __frame + 76 ))
#define local_a3 (*( undefined1 * )( __frame + 77 ))
#define local_a2 (*( undefined1 * )( __frame + 78 ))
#define local_a1 (*( undefined1 * )( __frame + 79 ))
#define local_a0 (*( undefined1 * )( __frame + 80 ))
#define local_9f (*( undefined1 * )( __frame + 81 ))
#define local_92 (*( undefined4 * )( __frame + 94 ))
#define local_8a (*( undefined1 * )( __frame + 102 ))
#define local_89 (*( undefined1 * )( __frame + 103 ))
#define local_88 (*( undefined1 * )( __frame + 104 ))
#define local_87 (*( uint * )( __frame + 105 ))
#define local_83 (*( uint * )( __frame + 109 ))
#define local_54 (*( undefined4 * )( __frame + 156 ))
#define local_50 (*( uint * )( __frame + 160 ))
#define local_4c (*( undefined4 * )( __frame + 164 ))
#define local_46 (*( undefined2 * )( __frame + 170 ))
#define local_44 (*( undefined2 * )( __frame + 172 ))
#define local_38 (*( undefined1 * )( __frame + 184 ))
#define local_37 (*( undefined1 * )( __frame + 185 ))
#define local_36 (*( undefined1 * )( __frame + 186 ))
#define local_30 (*( uint * )( __frame + 192 ))

  undefined1 uStack_cd;

  undefined1 auStack_9e [12];

  undefined1 auStack_7c [15];
  undefined1 auStack_6d [25];

  undefined1 auStack_48 [2];

  undefined1 auStack_40 [2];
  undefined1 auStack_3e [6];

  wifi_get_mac(auStack_40);
  memset(&local_f0,0,0x71);
  memcpy(&uStack_cd,auStack_3e,4);
  memset(&DAT_0048aa04,0,0x438);
  memset(&DAT_0048a8c0,0,0x144);
  DAT_0048ae8c = stimer_creat("findRobot",0xffffffff,0,0,FUN_00412df8);
  DAT_0048ae88 = stimer_creat("chassis power off",0xffffffff,0,0,FUN_00412e18);
  DAT_0048ae84 = stimer_creat("gimbal power off",0xffffffff,0,0,FUN_00412e0c);
  DAT_0048ae80 = stimer_creat("shooter power off",0xffffffff,0,0,FUN_00412e00);
  DAT_0048ae78 = stimer_creat("attacked 17mm timerout",0xffffffff,0,0,FUN_00412df0);
  DAT_0048ae7c = stimer_creat("attacked 42mm timerout",0xffffffff,0,0,FUN_00412de8);
  DAT_0048ae74 = stimer_creat("kick out timerout",0xffffffff,0,0,FUN_00413188);
  event_subscriber_init(&DAT_0048aea4,0);
  event_subscribe(&DAT_0048aea4,0x24,0x55,0x10,FUN_0041360c);
  event_subscribe(&DAT_0048aea4,0x1200,0x26,0x10,FUN_00414d48);
  event_subscribe(&DAT_0048aea4,0x1000,0x1a,0x10,FUN_004149d8);
  event_subscribe(&DAT_0048aea4,0x1600,0x19,8,FUN_004148d8);
  event_subscribe(&DAT_0048aea4,0x38,0x13,8,FUN_00412d5c);
  event_subscribe(&DAT_0048aea4,0x23,0x15a,2,FUN_004134e8);
  event_subscribe(&DAT_0048aea4,0x21,0x15,2,FUN_004131e0);
  event_subscribe(&DAT_0048aea4,0x85,0x11,2,FUN_00413108);
  event_subscribe(&DAT_0048aea4,2,0x15,0x10,FUN_00412e24);
  event_subscribe(&DAT_0048aea4,0x1204,0x1d,0x10,FUN_00412d00);
  event_subscribe(&DAT_0048aea4,0x37,0x15,2,FUN_00412da8);
  event_subscribe(&DAT_0048aea4,0x1418,0xa1,2,FUN_00412d6c);
  event_subscribe(&DAT_0048aea4,0xffff,0x11,1,FUN_004131a8);
  event_subscriber_init(&DAT_0048ae90,1);
  event_subscribe(&DAT_0048ae90,0x1700,0x25,0,0);
  uVar1 = DAT_00446434;
  do {
    event_msg_process(&DAT_0048aea4);
    iVar2 = RobotState_ModuleIsOnLine(0x20);
    if (iVar2 == 0) {
      iVar2 = WIFI_GetCurConnSsidType();
      if ((((iVar2 != 0) && (iVar2 = WIFI_GetSetupSsidType(), iVar2 != 0)) ||
          (iVar2 = get_systemtime_ms(1), (uint)(iVar2 - DAT_0048a8b8) < 5000)) &&
         ((iVar2 = RobotState_GetWorkMode(), iVar2 != 2 &&
          (iVar2 = get_systemtime_ms(1), 499 < (uint)(iVar2 - DAT_0048ae44))))) {
        DAT_0048ae44 = iVar2;
        if (wifi_connect_test == '\0') {
          gettimeofday((timeval *)&DAT_01897d00,(__timezone_ptr_t)0x0);
        }
        wifi_get_mac(auStack_48);
        local_54 = CONCAT22(local_46,local_44);
        uVar4 = sysparam_get_appver();
        local_50 = uVar4 << 0x18 | uVar4 >> 0x18 | uVar4 >> 8 & 0xff00 | (uVar4 & 0xff00) << 8;
        protocol_sendcfg_receiver(auStack_7c,0x80,0,0);
        protocol_sendcfg_attr(auStack_7c,1,0,0,0);
        protocol_sendcfg_version(auStack_7c,1);
        protocol_send(auStack_7c,0x20,&local_54,8);
      }
      GameState_SetServerLightEffect(0);
    }
    else {
      iVar2 = RobotCfgTab_GetValid();
      if (iVar2 == 0) {
        iVar2 = get_systemtime_ms(1);
        if (499 < (uint)(iVar2 - DAT_0048ae48)) {
          local_54 = 0;
          local_50 = 0;
          local_4c = 0;
          DAT_0048ae48 = iVar2;
          uVar6 = get_ext_speed_mon_en();
          local_54 = CONCAT13(uVar6,local_54._1_3_);
          protocol_sendcfg_receiver(auStack_7c,0x80,0,0);
          protocol_sendcfg_attr(auStack_7c,2,500,1,0);
          protocol_sendcfg_version(auStack_7c,1);
          protocol_send(auStack_7c,0x22,&local_54,0xc);
          if (DAT_01897cc5 == '\0') {
            gettimeofday((timeval *)&DAT_01897d10,(__timezone_ptr_t)0x0);
          }
        }
      }
      else {
        iVar2 = get_systemtime_ms(1);
        if (99 < (uint)(iVar2 - DAT_0048ae4c)) {
          DAT_0048ae4c = iVar2;
          iVar2 = GameState_GetCurHP();
          local_f0 = (ushort)((uint)iVar2 >> 8) & 0xff | (ushort)(iVar2 << 8);
          uVar3 = power_mgr_get_voltage(0);
          local_ee = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_current(0);
          local_ea = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_power(0);
          local_e6 = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_powerbuffer(0);
          local_e2 = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_voltage(1);
          local_de = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_voltage(2);
          local_d6 = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_power(1);
          local_da = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = power_mgr_get_power(2);
          local_d2 = HOST_ENDIAN_FLOAT(uVar3);
          local_ce = WIFI_GetCurRssi();
          event_msg_get_last(&DAT_0048ae90,0x1700,auStack_7c,0);
          memcpy(auStack_9e,auStack_6d,0x14);
          iVar2 = RobotState_ModuleIsOnLine(0xc);
          if (iVar2 == 0) {
            local_92 = DAT_0048ae50;
            uVar3 = HOST_ENDIAN_FLOAT();
            uVar3 = __addsf3(uVar3,uVar1);
            uVar4 = __fixsfsi(uVar3);
            local_c8 = local_c8 & 0xffffff00 | (uVar4 & 0xffff) >> 8;
            local_c4 = local_c4 & 0xffffff | uVar4 << 0x18;
            local_30 = 0xffffff00;
            uVar3 = HOST_ENDIAN_FLOAT(DAT_0048ae54);
            uVar3 = __addsf3(uVar3,DAT_00446434);
            uVar4 = __fixsfsi(uVar3);
            local_cc = local_cc & local_30 | (uVar4 & 0xffff) >> 8;
            local_c8 = local_c8 & 0xffffff | uVar4 << 0x18;
            uVar3 = DAT_0048ae58;
          }
          else {
            local_92 = DAT_0048ae5c;
            uVar3 = HOST_ENDIAN_FLOAT();
            uVar3 = __addsf3(uVar3,DAT_00446434);
            uVar4 = __fixsfsi(uVar3);
            local_c8 = local_c8 & 0xffffff00 | (uVar4 & 0xffff) >> 8;
            local_c4 = local_c4 & 0xffffff | uVar4 << 0x18;
            local_30 = 0xffffff00;
            uVar3 = HOST_ENDIAN_FLOAT(DAT_0048ae60);
            uVar3 = __addsf3(uVar3,DAT_00446434);
            uVar4 = __fixsfsi(uVar3);
            local_cc = local_cc & local_30 | (uVar4 & 0xffff) >> 8;
            local_c8 = local_c8 & 0xffffff | uVar4 << 0x18;
            uVar3 = DAT_0048ae64;
          }
          uVar3 = HOST_ENDIAN_FLOAT(uVar3);
          uVar3 = __addsf3(uVar3,DAT_00446434);
          uVar4 = __fixsfsi(uVar3);
          uVar7 = (uint)(short)(ushort)(byte)(local_c4 >> 0x18);
          local_c4 = local_c4 & 0xffffff | local_c8 << 0x18;
          uVar5 = local_cc << 0x18;
          local_cc = local_cc & 0xffffff00 | (int)(short)(ushort)(byte)(local_c8 >> 0x18);
          local_c8 = uVar7 | uVar5 |
                     ((uVar4 & 0xffff) >> 8 |
                     ((int)(((uVar4 & 0xffff) << 8 | uVar7) << 8) >> 0x10 & 0xffU) << 8) << 8;
          uVar6 = module_state_errno_get(0x11);
          local_c4._1_3_ = CONCAT12(uVar6,local_c4._2_2_);
          uVar6 = module_state_errno_get(0xe);
          local_c4 = CONCAT31(CONCAT21(local_c4._0_2_,uVar6),0xff);
          local_c0 = module_state_errno_get(0xf);
          local_bf = module_state_errno_get(0);
          local_be = 0xff;
          local_bd = module_state_errno_get(0xb);
          local_bc = module_state_errno_get(0xc);
          local_bb = module_state_errno_get(0xd);
          local_ba = module_state_errno_get(0x10);
          local_b9 = module_state_errno_get(1);
          local_b8 = module_state_errno_get(2);
          local_b7 = module_state_errno_get(3);
          local_b6 = module_state_errno_get(4);
          local_b5 = module_state_errno_get(5);
          local_b4 = module_state_errno_get(6);
          local_b3 = module_state_errno_get(7);
          local_b2 = module_state_errno_get(8);
          local_b1 = module_state_errno_get(9);
          local_b0 = module_state_errno_get(10);
          local_af = module_state_errno_get(0x12);
          local_ae = module_state_errno_get(0x13);
          local_ad = module_state_errno_get(0x14);
          local_ac = module_state_errno_get(0x15);
          local_ae = module_state_errno_get(0x16);
          local_ad = module_state_errno_get(0x17);
          local_ac = module_state_errno_get(0x18);
          local_ae = module_state_errno_get(0x19);
          local_a7 = module_state_errno_get(0x1a);
          local_a6 = module_state_errno_get(0x1b);
          local_a5 = module_state_errno_get(0x1c);
          local_a4 = module_state_errno_get(0x1d);
          local_a3 = module_state_errno_get(0x1e);
          local_a2 = module_state_errno_get(0x1f);
          local_a1 = 0xff;
          local_a0 = 0xff;
          local_9f = 0xff;
          power_mgr_get_switch_state_current(&local_38);
          local_8a = local_38;
          local_89 = local_37;
          local_88 = local_36;
          uVar8 = ntp_timestamp_us();
          uVar4 = (uint)((ulonglong)uVar8 >> 0x20);
          uVar5 = (uint)uVar8;
          local_87 = uVar5 << 0x18 | uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8
          ;
          local_83 = uVar4 << 0x18 | uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8
          ;
          protocol_send_server(1,0,0,0,1,&local_f0,0x71);
        }
      }
      if (DAT_0048a8bd == '\0') {
        iVar2 = get_systemtime_ms(1);
        if (499 < (uint)(iVar2 - DAT_0048ae40)) {
          DAT_0048ae40 = iVar2;
          protocol_sendcfg_receiver(auStack_7c,0x80,0,0);
          protocol_sendcfg_attr(auStack_7c,2,500,0,0);
          protocol_sendcfg_version(auStack_7c,1);
          protocol_send(auStack_7c,0x36,&local_54,1);
        }
      }
      if (DAT_0048a8bc == '\0') {
        iVar2 = get_systemtime_ms(1);
        if (999 < (uint)(iVar2 - DAT_0048ae3c)) {
          DAT_0048ae3c = iVar2;
          protocol_sendcfg_receiver(auStack_7c,0x80,0,0);
          protocol_sendcfg_attr(auStack_7c,2,500,0,0);
          protocol_sendcfg_version(auStack_7c,1);
          protocol_send(auStack_7c,0x1417,&local_54,1);
        }
      }
    }
    sleepms(1);
  } while( true );
}


