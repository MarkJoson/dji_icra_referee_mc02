/* 0041360c FUN_0041360c */

void FUN_0041360c(undefined4 param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  char cVar8;
  int iVar7;
  int iVar9;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined1 auStack_58 [24];
  unsigned char __pad16[16]; unsigned char __frame[4626];
#define local_40 (*( undefined4 * )( __frame + 0 ))
#define local_3c (*( undefined4 * )( __frame + 4 ))
#define local_38 (*( undefined4 * )( __frame + 8 ))
#define local_34 (*( ushort (*)[6] )( __frame + 12 ))

  local_34[0] = *(ushort *)(param_2 + 0x4d) >> 8 | *(ushort *)(param_2 + 0x4d) << 8;
  local_34[1] = *(ushort *)(param_2 + 0x4f) >> 8 | *(ushort *)(param_2 + 0x4f) << 8;
  local_34[2] = *(ushort *)(param_2 + 0x51) >> 8 | *(ushort *)(param_2 + 0x51) << 8;
  uVar6 = (uint)(*(ushort *)(param_2 + 0x4b) >> 8) | (*(ushort *)(param_2 + 0x4b) & 0xff) << 8;
  uVar2 = Power_GetThreshold();
  if (uVar2 != uVar6) {
    Power_SetThreshold((int)(short)uVar6);
  }
  cVar8 = *(char *)(param_2 + 0xf);
  if (cVar8 == '\x05') {
    iVar3 = GameState_GetProgress();
    if (iVar3 != 5) {
      PowerResetPowerBuffer();
    }
    cVar8 = *(char *)(param_2 + 0xf);
  }
  if ((cVar8 == '\x06') && (iVar3 = GameState_GetProgress(), iVar3 != 6)) {
    protocol_sendcfg_receiver(auStack_58,2,7,0x1f);
    protocol_sendcfg_attr(auStack_58,2,500,1,0);
    protocol_sendcfg_version(auStack_58,1);
    protocol_send(auStack_58,0x100a,0,0);
  }
  GameState_SetProgress(*(undefined1 *)(param_2 + 0xf));
  GameState_SetRemainTime(*(ushort *)(param_2 + 0x10) >> 8 | *(ushort *)(param_2 + 0x10) << 8);
  uVar2 = *(uint *)(param_2 + 0x12);
  GameState_SetUtcTime
            (uVar2 << 0x18 | uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8);
  GameState_SetLevel(*(undefined1 *)(param_2 + 0x1e));
  uVar2 = *(uint *)(param_2 + 0x1a);
  GameState_SetMaxHP(uVar2 << 0x18 | uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8
                    );
  uVar2 = *(uint *)(param_2 + 0x1f);
  GameState_SetServerLightEffect
            (uVar2 << 0x18 | uVar2 >> 0x18 | (uVar2 & 0xff0000) >> 8 | (uVar2 & 0xff00) << 8);
  iVar7 = 0;
  iVar3 = 0;
  do {
    iVar7 = param_2 + iVar7;
    uVar4 = HOST_ENDIAN_FLOAT(*(undefined4 *)(iVar7 + 0x23));
    GameState_SetShootHeat(iVar3,uVar4);
    uVar4 = HOST_ENDIAN_FLOAT(*(undefined4 *)(iVar7 + 0x2f));
    GameState_SetShootHeatThreshold(iVar3,uVar4);
    uVar4 = HOST_ENDIAN_FLOAT(*(undefined4 *)(iVar7 + 0x3b));
    iVar9 = iVar3 + 1;
    GameState_SetShootHeatCD(iVar3,uVar4);
    iVar7 = iVar9 * 4;
    iVar3 = iVar9;
  } while (iVar9 != 3);
  GameState_SetAliveState(*(ushort *)(param_2 + 0x47) >> 8 | *(ushort *)(param_2 + 0x47) << 8);
  puVar11 = &DAT_0048a8a0;
  puVar10 = &DAT_0048a8ac;
  uVar2 = 0;
  GameState_SetBaseInvertedShield
            (*(ushort *)(param_2 + 0x49) >> 8 | *(ushort *)(param_2 + 0x49) << 8);
  do {
    uVar4 = Shooter_GetSpeedThreshold(uVar2);
    uVar1 = local_34[uVar2];
    uVar5 = __floatsisf(uVar1);
    iVar3 = __nesf2(uVar4,uVar5);
    if (iVar3 != 0) {
      uVar4 = __floatunsisf(uVar1);
      Shooter_SetSpeedThreshold(uVar2,uVar4);
    }
    uVar5 = *puVar10;
    uVar4 = GameState_GetShootHeat(uVar2);
    iVar3 = __nesf2(uVar5,uVar4);
    if (iVar3 == 0) {
      uVar5 = *puVar11;
      uVar4 = GameState_GetShootHeatThreshold(uVar2);
      iVar3 = __nesf2(uVar5,uVar4);
      if (iVar3 != 0) goto LAB_00413990;
    }
    else {
LAB_00413990:
      uVar4 = GameState_GetShootHeat(uVar2);
      local_40 = HOST_ENDIAN_FLOAT(uVar4);
      uVar4 = GameState_GetShootHeatThreshold(uVar2);
      local_3c = HOST_ENDIAN_FLOAT(uVar4);
      uVar4 = Shooter_GetSpeedThreshold(uVar2);
      local_38 = HOST_ENDIAN_FLOAT(uVar4);
      if ((uVar2 & 0xff) == 1) {
        uVar4 = 1;
        uVar6 = 1;
LAB_00413a28:
        protocol_sendcfg_receiver(auStack_58,3,uVar4,uVar6);
      }
      else if ((uVar2 & 0xfd) == 0) {
        uVar4 = 0;
        uVar6 = uVar2;
        goto LAB_00413a28;
      }
      protocol_send_v0(auStack_58,0x1202,&local_40,0xc);
      uVar4 = GameState_GetShootHeat(uVar2);
      *puVar10 = uVar4;
      uVar4 = GameState_GetShootHeatThreshold(uVar2);
      *puVar11 = uVar4;
    }
    uVar2 = uVar2 + 1;
    puVar11 = puVar11 + 1;
    puVar10 = puVar10 + 1;
    if (uVar2 == 3) {
      uVar2 = *(uint *)(param_2 + 0x16);
      if ((((uVar2 & 0xff) == 0 && uVar2 >> 0x18 == 0) && (uVar2 >> 8 & 0xff00) == 0) &&
          (uVar2 & 0xff00) == 0) {
        iVar3 = GameState_GetCurHP();
        if (iVar3 < 1) {
          return;
        }
        enterDeadState();
        uVar2 = 0;
      }
      else {
        iVar3 = GameState_GetCurHP();
        if (iVar3 == 0) {
          enterLiveState();
        }
        uVar2 = *(uint *)(param_2 + 0x16);
        uVar2 = uVar2 << 0x18 | uVar2 >> 0x18 | uVar2 >> 8 & 0xff00 | (uVar2 & 0xff00) << 8;
      }
      GameState_SetCurHP(uVar2);
      return;
    }
  } while( true );
}


