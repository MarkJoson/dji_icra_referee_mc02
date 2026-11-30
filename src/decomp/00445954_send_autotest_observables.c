/* 00445954 send_autotest_observables */

/* WARNING: Removing unreachable block (ram,0x00445a30) */

void send_autotest_observables(void)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  void *pvVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined4 *puVar9;
  uint uVar10;
  short sVar11;
  undefined1 *puVar12;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define local_178 (*( undefined2 * )( __frame + 0 ))
#define local_176 (*( undefined2 * )( __frame + 2 ))
#define local_174 (*( undefined2 * )( __frame + 4 ))
#define local_34 (*( undefined4 * )( __frame + 324 ))
#define local_30 (*( uint * )( __frame + 328 ))

  undefined1 auStack_172 [294];
  undefined1 auStack_4c [24];

  uVar10 = 0;
  if (DAT_0189798c != 0) {
    for (; uVar10 < 0x1e; uVar10 = uVar10 + 1 & 0xffff) {
      iVar7 = uVar10 * 0x10;
      if ((((&DAT_0189799c)[iVar7] == '\x01') && ((&DAT_0189799a)[uVar10 * 8] != 0)) &&
         ((&DAT_0189799d)[iVar7] != '\0')) {
        iVar2 = autotest_port_get_systime_ms();
        if ((byte)(&DAT_0189799d)[iVar7] == 0) {
          trap(0x1c00);
        }
        if (1000 / (byte)(&DAT_0189799d)[iVar7] < (uint)(iVar2 - (&DAT_018979a0)[uVar10 * 4])) {
          local_34 = autotest_port_get_systime_ms();
          local_34 = local_34 / 0x14;
          puVar12 = auStack_172;
          memset(&local_178,0,300);
          puVar9 = *(undefined4 **)((&DAT_01897994)[uVar10 * 4] + 8);
          sVar1 = *(short_u *)((&DAT_01897994)[uVar10 * 4] + 0x16);
          uVar3 = autotest_port_get_systime_ms();
          (&DAT_018979a0)[uVar10 * 4] = uVar3;
          local_178 = (undefined2)uVar10;
          local_176 = local_34._0_2_;
          uVar8 = 0x126;
          local_174 = local_34._2_2_;
          for (sVar11 = 0; sVar11 != sVar1; sVar11 = sVar11 + 1) {
            uVar6 = (uint)*(byte *)(puVar9 + 3);
            if (uVar6 == 10) {
              uVar6 = (uint)*(ushort *)((int)puVar9 + 0xe);
              if (uVar6 == 0) {
                uVar6 = strlen((char *)*puVar9);
              }
              uVar4 = uVar6 & 0xff;
              if (uVar8 < uVar4 + 1) goto LAB_00445b90;
              *puVar12 = (char)uVar6;
              uVar8 = (uVar8 - 1) - uVar4;
              local_30 = uVar4;
              pvVar5 = memcpy(puVar12 + 1,(void *)*puVar9,uVar4);
              puVar12 = (undefined1 *)((int)pvVar5 + local_30);
            }
            else {
              uVar4 = 0;
              if ((uVar6 < 10) &&
                 (uVar4 = (uint)*(byte *)((int)&PTR_DAT_00474a1c + uVar6), uVar8 < uVar4))
              goto LAB_00445b90;
              uVar8 = uVar8 - uVar4;
              iVar7 = FUN_004444b0(puVar12,*puVar9);
              puVar12 = puVar12 + iVar7;
            }
            uVar8 = uVar8 & 0xffff;
            puVar9 = puVar9 + 4;
          }
          protocol_sendcfg_receiver
                    (auStack_4c,DAT_0048a5b0._0_1_,DAT_0048a5b0 >> 0x15 & 7,
                     DAT_0048a5b0 >> 0x10 & 0x1f);
          protocol_send_v0(auStack_4c,0xe0,&local_178,(0x126 - uVar8 & 0xffff) + 6);
        }
      }
LAB_00445b90:
    }
  }
  return;
}


