extern void dbgv(const char*,unsigned);
/* 0042b274 FUN_0042b274 */

void FUN_0042b274(void)

{
  bool bVar1;
  undefined **ppuVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined **ppuVar5;
  uint uVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined **ppuVar9;
  uint uVar10;
  uint uVar11;
  undefined **ppuVar12;
  undefined **ppuVar13;
  undefined **ppuVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined1 auStack_68 [24];
  undefined1 auStack_50 [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_38 (*( undefined4 * )( __frame + 0 ))
#define local_34 (*( undefined4 * )( __frame + 4 ))

  undefined *local_30;
  
  signal(1,FUN_0042aee0);
  signal(2,FUN_0042aee0);
  signal(3,FUN_0042aee0);
  PTR_LOOP_00489d38 = (undefined *)&PTR_LOOP_00489d34;
  PTR_LOOP_00489d34 = (undefined *)&PTR_LOOP_00489d34;
  sleep(2);
  event_subscriber_init(auStack_50,0);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x91);
  event_subscribe(auStack_50,0x91,0x200,0x20,FUN_0042b114);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x92);
  event_subscribe(auStack_50,0x92,0x200,0x10,FUN_0042b018);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x99);
  event_subscribe(auStack_50,0x99,0x200,0x10,FUN_0042a728);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x100);
  event_subscribe(auStack_50,0x100,0x200,0x200,FUN_0042acb0);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x101);
  event_subscribe(auStack_50,0x101,0x1f,0x20,FUN_0042ac10);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x102);
  event_subscribe(auStack_50,0x102,0x15,0x10,FUN_0042a840);
  dbgv("ca0",(unsigned)auStack_50); dbgv("ca1",0x1414);
  event_subscribe(auStack_50,0x1414,0x3d,0x10,FUN_0042a8c0);
  memset(&DAT_004918dc,0,0x21c);
  uVar11 = 0;
  do {
    uVar11 = uVar11 + 1;
    protocol_debug_process();
    event_msg_process(auStack_50);
    if (DAT_00491b50 <= uVar11) {
      if (-1 < DAT_00489d3c) {
        if (DAT_00489d3c == 0) {
          bVar1 = 500 < DAT_00491b48;
          DAT_00491b48 = DAT_00491b48 + 1;
          if (bVar1) {
            DAT_00491b48 = 0;
            DAT_00489d3c = -1;
            ppuVar12 = (undefined **)PTR_LOOP_00489d34;
            ppuVar13 = *(undefined ***)PTR_LOOP_00489d34;
            while (ppuVar14 = ppuVar12 + 2, ppuVar12 != &PTR_LOOP_00489d34) {
              if (ppuVar14 != (undefined **)0x0) {
                if (((undefined **)ppuVar12[2] != ppuVar14) &&
                   (ppuVar9 = ppuVar14, *(undefined ***)ppuVar12[2] != ppuVar14)) {
                  while (ppuVar2 = (undefined **)ppuVar12[2], ppuVar9 != *(undefined ***)ppuVar12[2]
                        ) {
                    while (ppuVar5 = (undefined **)*ppuVar2, ppuVar5 != ppuVar9) {
                      if (*(ushort *)(ppuVar5 + 2) < *(ushort *)(ppuVar2 + 2)) {
                        puVar4 = (undefined4 *)ppuVar2[1];
                        puVar8 = *ppuVar5;
                        *puVar4 = ppuVar5;
                        ppuVar5[1] = (undefined *)puVar4;
                        *ppuVar5 = (undefined *)ppuVar2;
                        ppuVar2[1] = (undefined *)ppuVar5;
                        *ppuVar2 = puVar8;
                        *(undefined ***)(puVar8 + 4) = ppuVar2;
                      }
                      else {
                        ppuVar2 = ppuVar5;
                      }
                    }
                    ppuVar9 = ppuVar2;
                  }
                }
                DAT_00491af8 = *(undefined1 *)(ppuVar12 + 4);
                uVar11 = (uint)ppuVar12[4] >> 0x10 & 0x1f;
                DAT_00491af9 = (byte)uVar11 | (byte)((uint)ppuVar12[4] >> 0x10) & 0xe0;
                DAT_00491b18 = 0;
                DAT_00491b1c = 0;
                DAT_00491b2c = 0xffffffff;
                DAT_00491b44 = 0xffffffff;
                DAT_00491b00 = ppuVar12[5];
                DAT_00491b28 = 0;
                DAT_00491b30 = 0;
                DAT_00491b40 = 0;
                DAT_00491afc = 0;
                uVar17 = DAT_00491b04;
                puVar8 = DAT_00491b00;
                uVar18 = DAT_00491b08;
                uVar19 = DAT_00491b0c;
                debug_log(4,
                          "@@ ====================================result:type:%d id:%d send:%d recv:%d interval:%d lenght %d\r\n"
                          ,DAT_00491af8,uVar11,DAT_00491b04,DAT_00491b00,DAT_00491b08,DAT_00491b0c);
                ppuVar9 = (undefined **)ppuVar12[2];
                ppuVar2 = *(undefined ***)ppuVar12[2];
                while (ppuVar9 != ppuVar14) {
                  if (ppuVar9 != (undefined **)0x0) {
                    uVar11 = (uint)*(ushort *)((int)ppuVar9 + 10);
                    DAT_00491b1c = uVar11 + DAT_00491b1c;
                    DAT_00491b18 = (uint)(DAT_00491b1c < uVar11) + DAT_00491b18;
                    uVar6 = (uint)*(ushort *)(ppuVar9 + 3);
                    DAT_00491b30 = uVar6 + DAT_00491b30;
                    uVar10 = uVar11;
                    if (uVar11 < DAT_00491b28) {
                      uVar10 = DAT_00491b28;
                    }
                    if (DAT_00491b2c < uVar11) {
                      uVar11 = DAT_00491b2c;
                    }
                    uVar3 = uVar6;
                    if (uVar6 < DAT_00491b40) {
                      uVar3 = DAT_00491b40;
                    }
                    if (DAT_00491b44 < uVar6) {
                      uVar6 = DAT_00491b44;
                    }
                    DAT_00491b28 = uVar10;
                    DAT_00491b2c = uVar11;
                    DAT_00491b40 = uVar3;
                    DAT_00491b44 = uVar6;
                    if (1 < *(ushort *)(ppuVar9 + 2) - DAT_00491afc) {
                      debug_log(4,"@@ lost %d ~ %d \r\n",DAT_00491afc,(uint)*(ushort *)(ppuVar9 + 2)
                                ,uVar17,puVar8,uVar18,uVar19);
                    }
                    DAT_00491afc = (uint)*(ushort *)(ppuVar9 + 2);
                    puVar7 = *ppuVar9;
                    puVar4 = (undefined4 *)ppuVar9[1];
                    *(undefined4 **)(puVar7 + 4) = puVar4;
                    *puVar4 = puVar7;
                    heap_free(ppuVar9);
                  }
                  ppuVar9 = ppuVar2;
                  ppuVar2 = (undefined **)*ppuVar2;
                }
                puVar4 = (undefined4 *)ppuVar12[1];
                puVar8 = *ppuVar12;
                *(undefined4 **)(puVar8 + 4) = puVar4;
                *puVar4 = puVar8;
                heap_free(ppuVar12);
                local_30 = DAT_00491b00;
                uVar15 = __floatunsidf(DAT_00491b00);
                uVar17 = (undefined4)((ulonglong)uVar15 >> 0x20);
                uVar16 = __floatundidf(DAT_00491b18,DAT_00491b1c);
                uVar16 = __divdf3((int)((ulonglong)uVar16 >> 0x20),(int)uVar16,uVar17,(int)uVar15);
                DAT_00491b20 = (undefined4)((ulonglong)uVar16 >> 0x20);
                DAT_00491b24 = (undefined4)uVar16;
                local_38 = DAT_00491b20;
                local_34 = DAT_00491b24;
                uVar16 = __floatunsidf(DAT_00491b30);
                uVar15 = __divdf3((int)((ulonglong)uVar16 >> 0x20),(int)uVar16,uVar17,(int)uVar15);
                DAT_00491b38 = (undefined4)((ulonglong)uVar15 >> 0x20);
                DAT_00491b3c = (undefined4)uVar15;
                debug_log(4,
                          "@@ [MC] lost:%5d  delay:%5.2f max:%5d min:%5d \n[POWER]lost:%5d  delay:%5.2f max:%5d min:%5d\r\n"
                         );
              }
              ppuVar12 = ppuVar13;
              ppuVar13 = (undefined **)*ppuVar13;
            }
          }
        }
        else {
          DAT_004918e0 = (ushort)DAT_00491b4c._2_1_ | (ushort)(DAT_00491b4c << 8);
          uVar15 = get_systemtime_64ms(1);
          DAT_004918e2 = (undefined4)((ulonglong)uVar15 >> 0x20);
          DAT_004918e6 = (undefined4)uVar15;
          DAT_004918ea = 0;
          DAT_004918ee = 0;
          DAT_004918f2 = 0xff;
          DAT_004918f3 = 0xff;
          DAT_004918f4 = 0x1f;
          DAT_004918f5 = 0;
          DAT_004918f6 = 0;
          DAT_004918f7 = 0;
          protocol_sendcfg_receiver(auStack_68,0xf,0,0);
          protocol_send_v0(auStack_68,0x100,&DAT_004918dc,DAT_00491b4c + 0x1c);
          DAT_004918dc = DAT_004918dc + 1;
          DAT_00489d3c = DAT_00489d3c + -1;
        }
      }
      uVar11 = 0;
    }
    sleepms(1);
  } while( true );
}


