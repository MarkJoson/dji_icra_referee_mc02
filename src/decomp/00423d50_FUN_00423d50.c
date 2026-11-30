#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 00423d50 FUN_00423d50 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00423d50(void)

{
  int iVar1;
  uint3 uVar2;
  int iVar3;
  undefined **ppuVar4;
  undefined4 uVar5;
  uint uVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  undefined4 uVar10;
  undefined *puVar11;
  undefined *puVar12;
  uint uVar13;
  undefined *puVar14;
  int iVar15;
  int iVar16;
  uint uVar17;
  int_u *piVar18;
  char *pcVar19;
  uint uVar20;
  undefined **ppuVar21;
  char cVar22;
  undefined8 uVar23;
  unsigned char __pad16[16]; unsigned char __frame[2090];
#define local_68 (*( char (*)[16] )( __frame + 0 ))
#define local_50 (*( uint * )( __frame + 24 ))
#define local_4c (*( uint * )( __frame + 28 ))
#define local_48 (*( char (*)[8] )( __frame + 32 ))
#define local_40 (*( uint * )( __frame + 40 ))
#define local_3c (*( uint * )( __frame + 44 ))
#define local_30 (*( uint * )( __frame + 56 ))
#define local_2c (*( uint * )( __frame + 60 ))
  undefined1 auStack_58 [8];

  undefined1 auStack_38 [8];

  DAT_004913c8 = stimer_creat("shooter_timer[0]",0xffffffff,0,0,FUN_00422220);
  DAT_004913cc = stimer_creat("shooter_timer[1]",0xffffffff,0,0,FUN_00422238);
  DAT_004913d0 = stimer_creat("shooter_timer[2]",0xffffffff,0,0,FUN_00422250);
  event_subscriber_init(&DAT_004913a4,0);
  event_subscribe(&DAT_004913a4,0x1200,0x26,2,FUN_00422ec0);
  event_subscribe(&DAT_004913a4,0x1502,0x12,2,FUN_00422270);
  iVar3 = 0;
  iVar15 = 0;
  do {
    iVar7 = 0;
    do {
      iVar16 = iVar7 * 2;
      iVar1 = iVar7 + iVar3;
      iVar7 = iVar7 + 4;
      *(undefined4 *)((int)&DAT_004913d4 + iVar1) =
           *(undefined4 *)((int)&DAT_004893e4 + iVar15 + iVar16);
    } while (iVar7 != 0x14);
    iVar3 = iVar3 + 0x14;
    iVar15 = iVar3 * 2;
  } while (iVar3 != 0x244);
  RobotState_ModuleOnlineDec(0);
  RobotState_ModuleOnlineDec(1);
  RobotState_ModuleOnlineDec(2);
  RobotState_ModuleOnlineDec(3);
  RobotState_ModuleOnlineDec(4);
  RobotState_ModuleOnlineDec(5);
  RobotState_ModuleOnlineDec(6);
  RobotState_ModuleOnlineDec(7);
  RobotState_ModuleOnlineDec(8);
  RobotState_ModuleOnlineDec(9);
  RobotState_ModuleOnlineDec(10);
  RobotState_ModuleOnlineDec(0xb);
  RobotState_ModuleOnlineDec(0xc);
  RobotState_ModuleOnlineDec(0xe);
  memset(&DAT_00491624,0,0x50);
  _DAT_00491618 = 0;
  DAT_0049161c = 0;
  DAT_00491620 = 0;
  puVar8 = &DAT_00491624;
  ppuVar21 = &PTR_FUN_004893e0;
  do {
    ppuVar4 = ppuVar21 + 2;
    *puVar8 = *ppuVar21;
    puVar12 = ppuVar21[1];
    puVar8[2] = 0;
    puVar8[1] = puVar12;
    puVar8 = puVar8 + 4;
    ppuVar21 = ppuVar4;
  } while (ppuVar4 != &PTR_FUN_00489408);
  iVar3 = sysparam_get_robotcolor();
  DAT_004913a0 = (undefined1)iVar3;
  if (iVar3 == 2) {
    DAT_004913c4._2_2_ = CONCAT11(100,(char)DAT_004913c4);
    DAT_004913c4 = (uint)DAT_004913c4._2_2_;
    DAT_004913be = 100;
    DAT_004913bc = 0;
    DAT_004913c0 = 100;
    DAT_004913c2 = 0;
  }
  else {
    DAT_004913c4._1_3_ = DAT_004913c4._1_3_ & 0xffff;
    uVar2 = DAT_004913c4._1_3_;
    DAT_004913c4 = CONCAT13(100,DAT_004913c4._1_3_);
    DAT_004913c4._2_2_ = (ushort)(byte)uVar2;
    DAT_004913be = 0;
    DAT_004913bc = DAT_004913c4._0_2_;
    DAT_004913c0 = 0;
    DAT_004913c2 = 100;
  }
  DAT_004913c1 = 0;
  iVar3 = 2;
  get_systemtime(1,auStack_38);
  do {
    pcVar19 = &DAT_00491618;
    uVar17 = 0;
    event_msg_process(&DAT_004913a4);
    do {
      if (*pcVar19 != '\0') {
        (&DAT_00491630)[uVar17 * 0x10] = pcVar19[1];
        uVar9 = uVar17 & 0xff;
        *pcVar19 = '\0';
        if (uVar9 == 2) {
          if (DAT_0049161c._1_1_ != '\0') {
            DAT_0049164c = 0;
          }
        }
        else if (uVar9 < 3) {
          if (uVar9 == 1) {
            if (DAT_0049161b != '\0') {
              DAT_0049163c = 0;
              FUN_00422af4(2);
              uVar10 = 2;
              goto LAB_004240b4;
            }
          }
          else {
LAB_00424078:
            if (DAT_00491619 != '\0') {
              DAT_0049162c = 0;
              FUN_00422af4(1);
              uVar10 = 1;
LAB_004240b4:
              FUN_00423904(uVar10,DAT_004913c4);
            }
          }
        }
        else if (uVar9 == 3) {
          if ((char)DAT_0049161c != '\0') {
            DAT_0049165c = 0;
          }
        }
        else {
          if (uVar9 != 4) goto LAB_00424078;
          if ((char)DAT_00491620 != '\0') {
            DAT_0049166c = 0;
          }
        }
      }
      uVar17 = uVar17 + 1;
      pcVar19 = pcVar19 + 2;
    } while (uVar17 != 5);
    uVar17 = GameState_GetLightEffect();
    uVar9 = GameState_GetServerLightEffect();
    uVar10 = GameState_GetShootHeat(0);
    uVar5 = GameState_GetShootHeatThreshold(0);
    iVar15 = __gtsf2(uVar10,uVar5);
    if (iVar15 < 1) {
LAB_00424188:
      DAT_00491674 = DAT_00491674 & 0xfffe;
    }
    else {
      uVar10 = GameState_GetShootHeatThreshold(0);
      iVar15 = __gtsf2(uVar10,0);
      if (iVar15 < 1) goto LAB_00424188;
      DAT_00491674 = DAT_00491674 | 1;
    }
    uVar10 = GameState_GetShootHeat(1);
    uVar5 = GameState_GetShootHeatThreshold(1);
    iVar15 = __gtsf2(uVar10,uVar5);
    if (iVar15 < 1) {
LAB_004241e8:
      DAT_00491674 = DAT_00491674 & 0xfffb;
    }
    else {
      uVar10 = GameState_GetShootHeatThreshold(1);
      iVar15 = __gtsf2(uVar10,0);
      if (iVar15 < 1) goto LAB_004241e8;
      DAT_00491674 = DAT_00491674 | 4;
    }
    uVar10 = GameState_GetShootHeat(2);
    uVar5 = GameState_GetShootHeatThreshold(2);
    iVar15 = __gtsf2(uVar10,uVar5);
    if (iVar15 < 1) {
LAB_00424248:
      DAT_00491674 = DAT_00491674 & 0xffef;
    }
    else {
      uVar10 = GameState_GetShootHeatThreshold(2);
      iVar15 = __gtsf2(uVar10,0);
      if (iVar15 < 1) goto LAB_00424248;
      DAT_00491674 = DAT_00491674 | 0x10;
    }
    RobotState_ModuleGetRealOffline(local_48);
    module_state_errno_fault_inuse_get(local_68);
    cVar22 = local_68[0];
    module_state_errno_fault_inuse_get(auStack_58);
    uVar13 = 1;
    local_2c = local_50;
    uVar20 = local_4c;
    if ((local_4c & 0x7fe) != 0) {
      do {
        local_30 = uVar13;
        uVar13 = module_state_errno_get(uVar13);
        if ((0x52 < uVar13) && (iVar15 = module_state_errno_get(local_30), iVar15 != 0xff)) {
          uVar13 = ~(1 << (local_30 & 0x1f));
          cVar22 = cVar22 + -1;
          local_2c = local_2c & (int)uVar13 >> 0x1f;
          uVar20 = uVar20 & uVar13;
        }
        uVar13 = local_30 + 1;
      } while (uVar13 != 0xb);
    }
    local_2c = local_40 | local_2c;
    uVar20 = local_3c | uVar20;
    uVar23 = RobotCfgTab_GetVitalModuleMask();
    uVar20 = uVar20 & (uint)uVar23;
    local_2c = local_2c & (uint)((ulonglong)uVar23 >> 0x20);
    iVar15 = RobotState_GetWorkMode();
    uVar13 = local_2c;
    if (iVar15 == 0) {
      uVar6 = DAT_00489868 | 2;
    }
    else {
      uVar6 = DAT_00489868 & 0xfffffffd;
    }
    if ((uVar9 & 8) == 0) {
      uVar6 = uVar6 & 0xfffffffb;
    }
    else {
      uVar6 = uVar6 | 4;
    }
    if ((uVar9 & 0x400) == 0) {
      uVar6 = uVar6 & 0xfffffff7;
    }
    else {
      uVar6 = uVar6 | 8;
    }
    if ((DAT_00491674 & 0x15) == 0) {
      uVar6 = uVar6 & 0xffffffef;
    }
    else {
      uVar6 = uVar6 | 0x10;
    }
    if ((DAT_00491674 & 0x2a) == 0) {
      DAT_00489868 = uVar6 & 0xffffffdf;
    }
    else {
      DAT_00489868 = uVar6 | 0x20;
    }
    if ((local_2c == 0 && uVar20 == 0) || (iVar15 = GameState_GetProgress(), iVar15 == 5)) {
      DAT_00489868 = DAT_00489868 & 0xffffffbf;
      if ((uVar13 != 0 || uVar20 != 0) ||
         ((cVar22 == '\0' && local_48[0] == '\0' || (iVar15 = GameState_GetProgress(), iVar15 == 5))
         )) goto LAB_0042446c;
      DAT_00489868 = DAT_00489868 | 0x80;
LAB_00424480:
      if ((cVar22 == '\0' && local_48[0] == '\0') || (iVar15 = GameState_GetProgress(), iVar15 != 5)
         ) goto LAB_004244bc;
      DAT_00489868 = DAT_00489868 | 0x100;
LAB_004244f0:
      uVar20 = DAT_00489868 & 0xfffffdff;
    }
    else {
      DAT_00489868 = DAT_00489868 | 0x40;
LAB_0042446c:
      DAT_00489868 = DAT_00489868 & 0xffffff7f;
      if (uVar13 == 0 && uVar20 == 0) goto LAB_00424480;
LAB_004244bc:
      DAT_00489868 = DAT_00489868 & 0xfffffeff;
      if ((uVar13 == 0 && uVar20 == 0) || (iVar15 = GameState_GetProgress(), iVar15 != 5))
      goto LAB_004244f0;
      uVar20 = DAT_00489868 | 0x200;
    }
    if ((uVar9 & 6) == 0) {
      uVar20 = uVar20 & 0xfffffbff;
    }
    else {
      uVar20 = uVar20 | 0x400;
    }
    if ((uVar9 & 1) == 0) {
      uVar20 = uVar20 & 0xfffff7ff;
    }
    else {
      uVar20 = uVar20 | 0x800;
    }
    if ((uVar9 & 0x80) == 0) {
      uVar20 = uVar20 & 0xffffefff;
    }
    else {
      uVar20 = uVar20 | 0x1000;
    }
    if ((uVar9 & 3) == 3) {
      DAT_00489868 = uVar20 | 0x2000;
    }
    else {
      DAT_00489868 = uVar20 & 0xffffdfff;
    }
    iVar15 = RobotState_GetWorkMode();
    if (iVar15 != 0) {
      if ((uVar17 & 0x200000) == 0) {
        DAT_00489868 = DAT_00489868 & 0xffffbfff;
      }
      else {
        DAT_00489868 = DAT_00489868 | 0x4000;
        iVar15 = GameState_GetCurHP();
        if (0 < iVar15) {
          DAT_00489614 = 0xffffffff;
        }
      }
      if ((uVar17 & 0x100000) == 0) {
        DAT_00489868 = DAT_00489868 & 0xffff7fff;
      }
      else {
        DAT_00489868 = DAT_00489868 | 0x8000;
      }
    }
    if ((uVar9 & 0x40) != 0) {
      DAT_00489868 = DAT_00489868 | 0x10000;
    }
    uVar20 = 100;
    iVar15 = GameState_GetMaxHP();
    if (0 < iVar15) {
      iVar15 = GameState_GetCurHP();
      iVar7 = GameState_GetMaxHP();
      if (iVar7 == 0) {
        trap(0x1c00);
      }
      uVar20 = (iVar15 * 100) / iVar7 & 0xff;
    }
    iVar15 = GameState_GetProgress();
    if (((iVar15 == 6) || (99 < DAT_00491678)) || (0x13 < uVar20)) {
      GameState_ClearLightEffectBits(0x1000000);
    }
    if ((uVar17 & 0x1000000) == 0) {
      DAT_00489868 = DAT_00489868 & 0xfffdffff;
    }
    else {
      DAT_00489868 = DAT_00489868 | 0x20000;
    }
    iVar15 = GameState_GetCurHP();
    if (iVar15 == 0) {
      uVar20 = DAT_00489868 | 0x40000;
    }
    else {
      uVar20 = DAT_00489868 & 0xfffbffff;
    }
    if ((uVar9 & 0x20) == 0) {
      uVar20 = uVar20 & 0xfff7ffff;
    }
    else {
      uVar20 = uVar20 | 0x80000;
    }
    if ((uVar9 & 0x100) == 0) {
      uVar20 = uVar20 & 0xffefffff;
    }
    else {
      uVar20 = uVar20 | 0x100000;
    }
    if ((uVar17 & 0x400000) == 0) {
      uVar20 = uVar20 & 0xffbfffff;
    }
    else {
      uVar20 = uVar20 | 0x400000;
    }
    if ((uVar17 & 0x2000000) == 0) {
      DAT_00489868 = uVar20 & 0xfbffffff;
    }
    else {
      DAT_00489868 = uVar20 | 0x4000000;
    }
    if (((uVar9 & 0x800) == 0) ||
       ((iVar15 = sysparam_get_robottype(), iVar15 != 0x80 &&
        (iVar15 = sysparam_get_robottype(), iVar15 != 4)))) {
      uVar17 = DAT_00489868 & 0xf7ffffff;
    }
    else {
      uVar17 = DAT_00489868 | 0x8000000;
    }
    if (lurk_state == '\x01') {
      DAT_00489868 = uVar17 | 0x10000000;
    }
    else {
      DAT_00489868 = uVar17 & 0xefffffff;
    }
    if (iVar3 == 1) {
      piVar18 = &DAT_00491624;
      ppuVar21 = &PTR_FUN_004893e0;
      do {
        if (*(char *)(piVar18 + 3) != '\0') {
          puVar11 = *ppuVar21;
          puVar12 = ppuVar21[1];
          iVar3 = 0;
          uVar17 = 0;
          do {
            puVar14 = (undefined *)((int_u *)((int)ppuVar21 + iVar3))[1];
            if ((puVar12 < puVar14) && ((1 << (uVar17 & 0x1f) & DAT_00489868) != 0)) {
              puVar11 = *(undefined **)((int)ppuVar21 + iVar3);
              puVar12 = puVar14;
            }
            uVar17 = uVar17 + 1;
            iVar3 = iVar3 + 0x28;
          } while (uVar17 != 0x1d);
          if (puVar12 != (undefined *)piVar18[1]) {
            if ((undefined *)*piVar18 != puVar11) {
              piVar18[2] = 0;
            }
            *piVar18 = (int)puVar11;
            piVar18[1] = (int)puVar12;
          }
          if (CBK(*piVar18)) {
            (*(code *)*piVar18)();
          }
        }
        piVar18 = piVar18 + 4;
        ppuVar21 = ppuVar21 + 2;
      } while ((ushort *)piVar18 != &DAT_00491674);
      iVar3 = 2;
    }
    else {
      iVar3 = 1;
    }
    sleepms_until(1,auStack_38,0x32);
  } while( true );
}


