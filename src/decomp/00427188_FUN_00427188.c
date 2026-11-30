extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 00427188 FUN_00427188 */

void FUN_00427188(void)

{
  ushort uVar1;
  unsigned m_slot=0,m_ra0=0;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  short_u *psVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 uVar8;
  uint uVar9;
  int iVar10;
  ushort uVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  short sVar15;
  unsigned char __pad16[16]; unsigned char __frame[8465];
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); m_slot=spv+932; m_ra0=*(volatile unsigned*)m_slot; if (!rm_quiet) dbgv("mon_ra0",m_ra0); }
#define local_150 (*( undefined1 * )( __frame + 0 ))
#define local_14f (*( undefined1 * )( __frame + 1 ))
#define local_14c (*( undefined4 * )( __frame + 4 ))
#define local_50 (*( undefined1 * )( __frame + 256 ))
#define local_48 (*( uint * )( __frame + 264 ))
#define local_30 (*( int_u * )( __frame + 288 ))

  ushort uStack_4f;
  uint uStack_4d;
  char cStack_49;

  undefined1 auStack_38 [8];

  armon_mon_init();
  event_publisher_init(&DAT_004916a4,0x20000001,4);
  event_publisher_init(&DAT_004916a0,0x20000002,8);
  event_subscriber_init(&DAT_0049168c,0);
  event_subscribe(&DAT_0049168c,0x1500,0x12,0x40,FUN_00426714);
  event_subscribe(&DAT_0049168c,0x80,0x29,0x10,FUN_0042651c);
  event_subscribe(&DAT_0049168c,0x1000,0x1a,0x10,FUN_004262bc);
  event_subscribe(&DAT_0049168c,0x1600,0x19,8,FUN_00426cd4);
  event_subscribe(&DAT_0049168c,0x1700,0x25,3,FUN_00426c08);
  event_subscribe(&DAT_0049168c,0x1200,0x26,0x10,FUN_004260b4);
  event_subscribe(&DAT_0049168c,0x24,0x55,0x10,FUN_00426714);
  event_subscribe(&DAT_0049168c,0x1805,0x41,0x40,FUN_004264a8);
  event_subscribe(&DAT_0049168c,0x1803,0x14,8,mon_power_mgr_switch_current_handler);
  event_subscribe(&DAT_0049168c,0x1303,0x12,8,mon_camera_country_handler);
  event_subscribe(&DAT_0049168c,0x1301,0x14,8,mon_camera_get_channel_2018_handler);
  event_subscribe(&DAT_0049168c,0x1305,0x12,8,mon_camera_get_channel_2019_handler);
  event_subscribe(&DAT_0049168c,0x1807,0x22,0x40,armor_acq_id);
  event_subscribe(&DAT_0049168c,0x1010,0x1d,0x40,armor_get_cpuid_handler);
  event_subscribe(&DAT_0049168c,0x20000003,4,1,FUN_00427b7c);
  event_subscribe(&DAT_0049168c,0x1401,0x17,2,FUN_00426008);
  event_subscribe(&DAT_0049168c,0x1404,0x17,2,FUN_00425fb4);
  event_subscribe(&DAT_0049168c,0x1406,0x15,2,FUN_00425f14);
  event_subscribe(&DAT_0049168c,0x1407,0x15,2,FUN_00425e9c);
  event_subscribe(&DAT_0049168c,0x140e,0x21,2,FUN_00425e30);
  event_subscribe(&DAT_0049168c,0x2f,0x111,0x20,FUN_00426338);
  event_subscribe(&DAT_0049168c,0x1018,0x1d,0x10,armor_get_cfg_handler);
  event_subscribe(&DAT_0049168c,0x1019,0x12,0x10,armor_req_cfg_handler);
  event_subscribe(&DAT_0049168c,0x32,0x12,8,FUN_00425ddc);
  event_subscribe(&DAT_0049168c,0x31,0x26,8,FUN_00425dc0);
  event_subscribe(&DAT_0049168c,0x1419,0x50,2,FUN_00425db8);
  debug_log_severit_set(4);
  uVar2 = sysparam_get_robottype();
  uVar3 = sysparam_get_robotid();
  uVar4 = sysparam_get_appver();
  debug_log_init(uVar2,uVar3,1,0,0,0x10001,
                 uVar4 << 0x18 | uVar4 >> 0x18 | uVar4 >> 8 & 0xff00 | (uVar4 & 0xff00) << 8);
  RobotState_SetWorkMode(0);
  uVar2 = sysparam_get_robottype();
  RobotCfgTab_Load(uVar2);
  uVar2 = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(uVar2);
  psVar5 = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*psVar5);
  iVar6 = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(iVar6 + 2));
  GameState_SetLevel(1);
  FUN_0042614c(0xff,7,0x1f);
  uVar2 = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(uVar2);
  iVar6 = 0;
  do {
    uVar2 = RobotCfgTab_GetHeatLimit(iVar6);
    uVar3 = RobotCfgTab_GetSpeedLimit(iVar6);
    uVar7 = RobotCfgTab_GetFreqLimit(iVar6);
    Shooter_CalcInit(iVar6,uVar2,uVar3,uVar7);
    uVar2 = Shooter_GetHeatThreshold(iVar6);
    uVar2 = __floatsisf(uVar2);
    iVar10 = iVar6 + 1;
    GameState_SetShootHeatThreshold(iVar6,uVar2);
    iVar6 = iVar10;
  } while (iVar10 != 3);
  sVar15 = 2;
  sVar14 = 5;
  sVar13 = 5;
  sVar12 = 10;
  uVar11 = 100;
  get_systemtime(1,auStack_38);
  do {
    event_msg_process(&DAT_0049168c);
    if (uVar11 < 2) {
      if (uVar11 == 1) {
        iVar6 = sysparam_get_fun_en(0);
        if (iVar6 == 0) {
          iVar6 = RobotState_GetArea();
          if ((iVar6 != 0) || (iVar6 = RobotState_GetWorkMode(), iVar6 != 0)) goto LAB_00427728;
          prepare_work_mode(7);
        }
        else {
          enter_offline_mode();
        }
      }
      uVar11 = 0;
    }
    else {
      uVar11 = uVar11 - 1;
    }
LAB_00427728:
    uVar2 = Shooter_GetHeat(0);
    uVar3 = Shooter_GetHeat(1);
    uVar2 = __addsf3(uVar2,uVar3);
    uVar3 = Shooter_GetHeat(2);
    uVar2 = __addsf3(uVar2,uVar3);
    iVar6 = __gtsf2(uVar2,0);
    uVar4 = 0;
    if (0 < iVar6) {
      do {
        uVar2 = Shooter_GetHeat(uVar4);
        iVar6 = __gtsf2(uVar2,0);
        if (0 < iVar6) {
          iVar6 = GameState_GetMaxHP();
          if (iVar6 < 1) {
LAB_00427868:
            uVar2 = 0;
          }
          else {
            local_30 = GameState_GetCurHP(uVar4);
            iVar6 = GameState_GetMaxHP();
            if (iVar6 == 0) {
              trap(0x1c00);
            }
            if ((0x13 < ((local_30 * 100) / iVar6 & 0xffU)) ||
               (iVar6 = sysparam_get_robottype(uVar4), iVar6 != 1)) goto LAB_00427868;
            uVar2 = 1;
          }
          iVar6 = Shooter_HeatCD(uVar4,uVar2);
          if ((iVar6 != 0) && (local_30 = iVar6, iVar6 = RobotState_GetWorkMode(), iVar6 == 1)) {
            local_14f = (undefined1)local_30;
            local_150 = (undefined1)uVar4;
            local_14c = Shooter_GetHurtPercent(uVar4);
            event_publish(&DAT_004916a0,&local_150,8);
          }
          uVar2 = Shooter_GetHeat(uVar4);
          RobotState_SetShootHeat(uVar4,uVar2);
          iVar6 = RobotState_GetWorkMode();
          if (iVar6 == 1) {
            uVar2 = Shooter_GetHeat(uVar4);
            GameState_SetShootHeat(uVar4,uVar2);
            uVar2 = GameState_GetShootHeat(uVar4);
            uVar2 = HOST_ENDIAN_FLOAT(uVar2);
            local_50 = (undefined1)((uint)uVar2 >> 0x18);
            uStack_4f = (ushort)((uint)uVar2 >> 8);
            uStack_4d._0_1_ = (undefined1)uVar2;
            uVar2 = GameState_GetShootHeatThreshold(uVar4);
            uVar2 = HOST_ENDIAN_FLOAT(uVar2);
            uStack_4d._1_3_ = (undefined3)((uint)uVar2 >> 8);
            cStack_49 = (char)uVar2;
            uVar2 = Shooter_GetSpeedThreshold(uVar4);
            local_48 = HOST_ENDIAN_FLOAT(uVar2);
            if ((uVar4 & 0xff) == 1) {
              uVar2 = 1;
              uVar9 = 1;
LAB_00427934:
              protocol_sendcfg_receiver(&local_150,3,uVar2,uVar9);
            }
            else if ((uVar4 & 0xfd) == 0) {
              uVar2 = 0;
              uVar9 = uVar4;
              goto LAB_00427934;
            }
            protocol_send_v0(&local_150,0x1202,&local_50,0xc);
          }
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 != 3);
    }
    iVar6 = sysparam_get_robottype();
    if (iVar6 == 0x80) {
      local_50 = GameState_GetProgress();
      iVar6 = GameState_GetMaxHP();
      if (iVar6 < 1) {
        cStack_49 = 'd';
      }
      else {
        iVar6 = GameState_GetCurHP();
        iVar10 = GameState_GetMaxHP();
        if (iVar10 == 0) {
          trap(0x1c00);
        }
        cStack_49 = (char)((iVar6 * 100) / iVar10);
      }
      if ((cStack_49 == '\0') && (iVar6 = GameState_GetCurHP(), 0 < iVar6)) {
        cStack_49 = '\x01';
      }
      iVar6 = GameState_GetRemainTime();
      uVar1 = uStack_4f;
      uStack_4f = (ushort)((uint)iVar6 >> 8) | (ushort)(iVar6 << 8);
      uVar4 = CONCAT31(CONCAT12(local_50,uVar1),uStack_4d._0_1_) & 0xff0000ff;
      local_50 = (undefined1)(uVar4 >> 0x18);
      uStack_4d._0_1_ = (undefined1)uVar4;
      uVar4 = GameState_GetUtcTime();
      uStack_4d = uVar4 << 0x18 | uVar4 >> 0x18 | uVar4 >> 8 & 0xff00 | (uVar4 & 0xff00) << 8;
      uVar8 = GameState_GetAliveState();
      local_48 = CONCAT13(uVar8,local_48._1_3_) & 0x1ffffff;
      protocol_sendcfg_receiver(&local_150,0x93,0,0);
      protocol_send_v0(&local_150,0x2001,&local_50,0xb);
    }
    if (sVar13 == 0) {
      sVar13 = 5;
      armor_loop_handler();
    }
    else {
      sVar13 = sVar13 + -1;
    }
    if (sVar14 == 0) {
      sVar14 = 5;
      camera_loop_handle();
    }
    else {
      sVar14 = sVar14 + -1;
    }
    if (sVar15 == 0) {
      sVar15 = 2;
      power_mgr_loop();
    }
    else {
      sVar15 = sVar15 + -1;
    }
    if (sVar12 == 0) {
      sVar12 = 10;
      module_state_errno_self_loop();
    }
    else {
      sVar12 = sVar12 + -1;
    }
    if ((PTR_DAT_00489870._0_1_ != '\0') && (iVar6 = RobotCfgTab_GetValid(), iVar6 != 0)) {
      memset(&local_150,0,0x100);
      protocol_sendcfg_receiver(&local_50,0xff,7,0x1f);
      protocol_sendcfg_version(&local_50,1);
      protocol_sendcfg_attr(&local_50,1,0,0,0);
      protocol_send(&local_50,0x2f,&local_150,0x100);
      PTR_DAT_00489870._0_1_ = '\0';
    }
    RobotState_ModuleOfflineCntDec(FUN_004263c0);
    sleepms_until(1,auStack_38,100);
  } while( true );
}


