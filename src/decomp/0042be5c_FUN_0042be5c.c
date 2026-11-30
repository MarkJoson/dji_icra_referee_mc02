/* 0042be5c FUN_0042be5c */

void FUN_0042be5c(void)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined2 uVar7;
  undefined4 uVar6;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  undefined8 uVar11;
  unsigned char __pad16[16]; unsigned char __frame[5904];
#define local_68 (*( undefined1 * )( __frame + 0 ))
#define local_67 (*( undefined1 * )( __frame + 1 ))
#define local_66 (*( ushort * )( __frame + 2 ))
#define local_64 (*( ushort * )( __frame + 4 ))
#define local_62 (*( ushort * )( __frame + 6 ))
#define local_60 (*( undefined4 * )( __frame + 8 ))
#define local_5c (*( ushort * )( __frame + 12 ))
#define local_51 (*( undefined1 * )( __frame + 23 ))
#define local_40 (*( undefined4 * )( __frame + 40 ))
#define local_3c (*( undefined4 * )( __frame + 44 ))
#define local_38 (*( undefined4 * )( __frame + 48 ))
#define local_34 (*( undefined4 * )( __frame + 52 ))
#define local_30 (*( uint * )( __frame + 56 ))

  undefined1 uStack_5a;
  undefined1 uStack_59;
  ushort uStack_58;
  undefined1 uStack_56;
  undefined1 uStack_55;
  ushort uStack_54;
  undefined1 uStack_52;

  ushort uStack_50;
  byte bStack_4e;

  event_subscriber_init(&DAT_00491d18,0);
  event_subscribe(&DAT_00491d18,0x1200,0x26,2,FUN_0042bd34);
  event_subscribe(&DAT_00491d18,0x1000,0x1a,6,FUN_0042bcb0);
  event_subscribe(&DAT_00491d18,0x28,0x93,0x10,FUN_0042bae4);
  event_subscribe(&DAT_00491d18,0x2a,0x93,0x10,FUN_0042bae4);
  event_subscribe(&DAT_00491d18,0x1800,0x93,0x10,FUN_0042b98c);
  event_subscribe(&DAT_00491d18,0x1204,0x1d,2,FUN_0042b8b0);
  event_subscriber_init(&DAT_00491d04,1);
  uVar10 = 0;
  event_subscribe(&DAT_00491d04,0x1700,0x25,0,0);
  uVar9 = 0;
  uVar8 = 0;
  bVar2 = false;
  bVar1 = false;
  event_subscribe(&DAT_00491d04,0x1204,0x1d,0,0);
  do {
    event_msg_process(&DAT_00491d18);
    bVar1 = !bVar1;
    if (!bVar1) {
      uVar4 = GameState_GetShootHeat(0);
      iVar5 = __fixunssfsi(uVar4);
      local_60 = CONCAT22(local_60._0_2_,(ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8));
      uVar4 = GameState_GetShootHeat(2);
      iVar5 = __fixunssfsi(uVar4);
      local_5c = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = GameState_GetShootHeat(1);
      uVar7 = __fixunssfsi(uVar4);
      uStack_5a = (undefined1)uVar7;
      uStack_59 = (undefined1)((ushort)uVar7 >> 8);
      FUN_0042bc2c(0x202,&local_68,0x10);
    }
    if (bVar2) {
      local_40 = 0;
      local_3c = 0;
      local_38 = 0;
      local_34 = 0;
      iVar5 = event_msg_get_last(&DAT_00491d04,0x1700,&local_68,0);
      if (iVar5 == 0) {
        local_40 = CONCAT31(CONCAT12(uStack_59,uStack_58),uStack_56);
        local_3c = CONCAT31(CONCAT12(uStack_55,uStack_54),uStack_52);
        local_38 = CONCAT31(CONCAT12(local_51,uStack_50),bStack_4e);
      }
      iVar5 = RobotState_ModuleIsOnLine(0xc);
      if (iVar5 == 0) {
        local_34 = DAT_00491ce0;
      }
      else {
        local_34 = DAT_00491cec;
      }
      bVar2 = false;
      FUN_0042bc2c(0x203,&local_40,0x10);
    }
    else {
      bVar2 = true;
    }
    uVar8 = uVar8 + 1;
    if (9 < uVar8) {
      power_mgr_get_switch_state_current(&local_40);
      uVar8 = 0;
      local_68 = sysparam_get_robotid();
      local_67 = GameState_GetLevel();
      iVar5 = GameState_GetCurHP();
      local_66 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      iVar5 = GameState_GetMaxHP();
      local_64 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = GameState_GetShootHeatCD(0);
      iVar5 = __fixunssfsi(uVar4);
      local_62 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = GameState_GetShootHeatThreshold(0);
      iVar5 = __fixunssfsi(uVar4);
      local_60._0_2_ = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = Shooter_GetSpeedThreshold(0);
      iVar5 = __fixunssfsi(uVar4);
      local_60 = CONCAT22(local_60._0_2_,(ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8));
      uVar4 = GameState_GetShootHeatCD(2);
      iVar5 = __fixunssfsi(uVar4);
      local_5c = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = GameState_GetShootHeatThreshold(2);
      uVar7 = __fixunssfsi(uVar4);
      uStack_5a = (undefined1)uVar7;
      uStack_59 = (undefined1)((ushort)uVar7 >> 8);
      uVar4 = Shooter_GetSpeedThreshold(2);
      iVar5 = __fixunssfsi(uVar4);
      uStack_58 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = GameState_GetShootHeatCD(1);
      uVar7 = __fixunssfsi(uVar4);
      uStack_56 = (undefined1)uVar7;
      uStack_55 = (undefined1)((ushort)uVar7 >> 8);
      uVar4 = GameState_GetShootHeatThreshold(1);
      iVar5 = __fixunssfsi(uVar4);
      uStack_54 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      uVar4 = Shooter_GetSpeedThreshold(1);
      uVar7 = __fixunssfsi(uVar4);
      uStack_52 = (undefined1)uVar7;
      local_51 = (undefined1)((ushort)uVar7 >> 8);
      iVar5 = Power_GetThreshold();
      uStack_50 = (ushort)((uint)iVar5 >> 8) & 0xff | (ushort)(iVar5 << 8);
      bStack_4e = bStack_4e & 0xf8 | local_40._1_1_ != '\x01' | (local_40._0_1_ != '\x01') << 1 |
                  (local_40._2_1_ != '\x01') << 2;
      FUN_0042bc2c(0x201,&local_68,0x1b);
    }
    uVar9 = uVar9 + 1;
    if (99 < uVar9) {
      RobotState_ModuleGetRealOffline(&local_68);
      uVar3 = CONCAT31(CONCAT21(local_5c,uStack_5a),uStack_59);
      local_30 = local_60;
      uVar11 = RobotCfgTab_GetVitalModuleMask();
      uVar9 = 0;
      if (((uint)((ulonglong)uVar11 >> 0x20) & local_30) != 0 || ((uint)uVar11 & uVar3) != 0) {
        local_40 = CONCAT13(0x10,local_40._1_3_);
        FUN_0042bc2c(0x206,&local_40,1);
        uVar9 = 0;
      }
    }
    uVar10 = uVar10 + 1;
    if (9 < uVar10) {
      iVar5 = Power_GetThreshold();
      if (0 < iVar5) {
        uVar4 = Power_GetPower();
        uVar6 = Power_GetThreshold();
        uVar6 = __floatsisf(uVar6);
        iVar5 = __gtsf2(uVar4,uVar6);
        uVar10 = 0;
        if (iVar5 < 1) goto LAB_0042c3fc;
        uVar4 = Power_GetPowerBuffer();
        iVar5 = __lesf2(uVar4,0);
        if (iVar5 < 1) {
          local_68 = 0x40;
          FUN_0042bc2c(0x206,&local_68,1);
        }
      }
      uVar10 = 0;
    }
LAB_0042c3fc:
    sleepms(10);
  } while( true );
}


