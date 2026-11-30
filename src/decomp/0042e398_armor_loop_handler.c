/* 0042e398 armor_loop_handler */

void armor_loop_handler(void)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  uint uVar6;
  int iVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  undefined **ppuVar10;
  char cVar12;
  int iVar11;
  uint uVar13;
  undefined *puVar14;
  ushort *puVar15;
  uint uVar16;
  undefined *__s1;
  undefined *puVar17;
  uint uVar18;
  undefined1 auStack_c0 [100];
  unsigned char __pad16[16]; unsigned char __frame[4153];
#define local_5c (*( byte (*)[24] )( __frame + 0 ))
#define local_44 (*( char * )( __frame + 24 ))
#define local_34 (*( byte (*)[4] )( __frame + 40 ))

  undefined1 auStack_43 [15];

  undefined *local_30;
  
  switch(DAT_00491eb0) {
  case 0:
    memset(&DAT_00491ec0,0,0x8e);
    memset(&DAT_00491f50,0,0x8e);
    file_read("/etc/robomaster/config/armor_cpuid",&DAT_00491f50,0x8e,0);
    goto LAB_0042e564;
  case 1:
    memset(&DAT_00491f50,0,0x8e);
    protocol_sendcfg_receiver(auStack_c0,2,7,0x1f);
    protocol_sendcfg_attr(auStack_c0,1,0,0,0);
    protocol_sendcfg_version(auStack_c0,1);
    protocol_send(auStack_c0,0x1010,0,0);
    DAT_00491ebc = get_systemtime_ms(1);
    DAT_00491eb0 = 2;
    break;
  case 2:
    uVar6 = get_systemtime_ms(1);
    if (uVar6 <= DAT_00491ebc + 1000U) {
      return;
    }
    puVar8 = &DAT_00491f52;
    FUN_0042ded4();
    for (uVar6 = 0; uVar6 < DAT_00491f50; uVar6 = uVar6 + 1) {
      FUN_0042df74(puVar8);
      puVar8 = puVar8 + 0xe;
    }
    ppuVar9 = (undefined **)PTR_LOOP_00489d40;
    ppuVar10 = *(undefined ***)PTR_LOOP_00489d40;
    while (ppuVar9 != &PTR_LOOP_00489d40) {
      puVar4 = (undefined4 *)ppuVar9[1];
      puVar8 = *ppuVar9;
      *(undefined4 **)(puVar8 + 4) = puVar4;
      *puVar4 = puVar8;
      heap_free();
      ppuVar9 = ppuVar10;
      ppuVar10 = (undefined **)*ppuVar10;
    }
    memset(&DAT_00491ec0,0,0x8e);
LAB_0042e564:
    DAT_00491eb0 = 3;
    break;
  case 3:
    uVar13 = 0;
    pbVar5 = (byte *)RobotCfgTab_GetModuleNum();
    uVar18 = (*pbVar5 & 0xf) + (uint)(*pbVar5 >> 4);
    uVar6 = 0;
    while (uVar13 < uVar18) {
      uVar16 = (uVar13 & 0xff) + 1 & 0xff;
      iVar7 = module_state_errno_get(uVar16);
      if ((iVar7 == 0) && (iVar7 = RobotState_ModuleIsOnLine(uVar16), iVar7 != 0)) {
        uVar13 = uVar13 + 1;
      }
      else {
        if (uVar6 < 2) {
          local_34[uVar6] = (byte)uVar13;
        }
        uVar6 = uVar6 + 1 & 0xff;
        uVar13 = uVar13 + 1;
      }
    }
    if (DAT_00491ec0 == '\0') {
      if (uVar6 != 1) {
        DAT_00491eb8 = 0;
        return;
      }
      if (DAT_00491eb8 == 0) {
        DAT_00491eb8 = 1;
        return;
      }
      do {
        uVar6 = uVar18 & 0xff;
        if (9 < uVar18) {
          uVar6 = 0;
          if (uVar18 == 10) {
            return;
          }
          break;
        }
        iVar7 = RobotState_ModuleIsOnLine(uVar6 + 1 & 0xff);
        uVar18 = uVar18 + 1;
      } while (iVar7 == 0);
      local_5c[0] = local_34[0];
      protocol_sendcfg_receiver(auStack_c0,2,7,uVar6);
      protocol_sendcfg_attr(auStack_c0,1,0,0,0);
      protocol_sendcfg_version(auStack_c0,1);
      protocol_send(auStack_c0,0x1005,local_5c,1);
      iVar7 = get_systemtime_ms(1);
      DAT_00491ebc = iVar7 + 5000;
    }
    else {
      if (DAT_00491ec0 != '\x02') {
        DAT_00491eb8 = 0;
        return;
      }
      if (uVar6 != 2) {
        DAT_00491eb8 = 0;
        return;
      }
      if (DAT_00491eb8 == 0) {
        DAT_00491eb8 = 1;
        return;
      }
      uVar6 = (uint)DAT_00491f50;
      DAT_00491eb8 = 0;
      __s1 = &DAT_00491ec2;
      puVar8 = (undefined *)0x2;
      puVar17 = (undefined *)0x0;
      do {
        puVar14 = &DAT_00491f52;
        for (uVar18 = 0; (int)uVar18 < (int)uVar6; uVar18 = uVar18 + 1) {
          local_30 = puVar8;
          iVar7 = memcmp(__s1,puVar14,0xc);
          puVar14 = puVar14 + 0xe;
          puVar8 = local_30;
          if (iVar7 == 0) break;
        }
        puVar14 = puVar17 + 1;
        if (uVar18 == uVar6) {
          iVar7 = (int)puVar17 << 1;
          puVar14 = puVar17;
          goto LAB_0042e828;
        }
        __s1 = __s1 + 0xe;
        puVar17 = puVar14;
      } while (puVar14 != puVar8);
      iVar7 = (int)puVar14 * 2;
LAB_0042e828:
      iVar11 = (int)puVar14 * 0x10;
      uVar6 = *(ushort *)((int)&DAT_00491ece + (iVar11 - iVar7)) - 0x240;
      uVar18 = local_34[0] + 0x240;
      if (local_34[0] == uVar6) {
        uVar18 = 0;
      }
      if (local_34[1] != uVar6) {
        uVar18 = local_34[1] + 0x240;
      }
      puVar17 = &DAT_00491ec2 + (iVar11 - iVar7);
      FUN_0042df74(puVar17);
      puVar15 = &DAT_00491f5e;
      puVar8 = puVar17;
      for (uVar6 = 0; uVar6 < DAT_00491f50; uVar6 = uVar6 + 1) {
        if (*puVar15 == uVar18) {
          local_30 = puVar8;
          memcpy(puVar15 + -6,puVar8,0xc);
          puVar8 = local_30;
        }
        puVar15 = puVar15 + 7;
      }
      FUN_0042ded4();
      local_44 = (char)uVar18 + -0x40;
      memcpy(auStack_43,&DAT_00491ec2 + (iVar11 - iVar7),0xc);
      protocol_sendcfg_receiver(local_5c,2,7,0x1f);
      protocol_sendcfg_attr(local_5c,1,0,0,0);
      protocol_sendcfg_version(local_5c,1);
      protocol_send(local_5c,0x1011,&local_44,0xd);
      FUN_0042def0(auStack_c0,puVar17);
      DAT_00491ebc = get_systemtime_ms(1);
    }
    DAT_00491eb0 = 4;
    break;
  case 4:
    uVar6 = get_systemtime_ms(1);
    if (DAT_00491ebc + 1000U < uVar6) {
      DAT_00491eb0 = 1;
      return;
    }
    return;
  case 5:
    cVar12 = '\0';
    pbVar5 = (byte *)RobotCfgTab_GetModuleNum();
    bVar1 = *pbVar5;
    bVar2 = *pbVar5;
    uVar6 = 0;
    while (bVar3 = uVar6 < (bVar1 & 0xf) + (uint)(bVar2 >> 4), uVar6 = uVar6 + 1, bVar3) {
      iVar7 = module_state_errno_get(uVar6 & 0xff);
      if ((iVar7 != 0) || (iVar7 = RobotState_ModuleIsOnLine(uVar6 & 0xff), iVar7 == 0)) {
        cVar12 = cVar12 + '\x01';
      }
    }
    if (cVar12 != '\0') {
      DAT_00491eb4 = 0;
      return;
    }
    if (DAT_00491eb4 < 5) {
      DAT_00491eb4 = DAT_00491eb4 + 1;
      return;
    }
    DAT_00491eb4 = 0;
    DAT_00491eb0 = 1;
  }
  return;
}


