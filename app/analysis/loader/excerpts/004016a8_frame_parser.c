/* 004016a8 FUN_004016a8 */

void FUN_004016a8(void)

{
  undefined *puVar1;
  int iVar2;
  byte bVar4;
  ushort uVar3;
  char cVar5;
  ushort uVar6;
  uint uVar7;
  undefined4 *puVar8;
  
  puVar1 = PTR___bss_start_0040180c;
  uVar7 = 0;
  *PTR___bss_start_0040180c = 0;
  do {
    puVar8 = (undefined4 *)(PTR_DAT_00401810 + uVar7 * 0x210);
LAB_004016bc:
    iVar2 = FUN_00401f64(*puVar8);
    if (iVar2 != 0) {
      do {
        bVar4 = FUN_00401d48(*puVar8);
        uVar3 = (ushort)bVar4;
        switch(*(undefined1 *)((int)puVar8 + 0x20a)) {
        case 0:
          goto switchD_004016de_caseD_0;
        case 1:
          uVar6 = *(ushort *)(puVar8 + 0x83);
          *(ushort *)(puVar8 + 2) = uVar3;
          *(ushort *)(puVar8 + 0x83) = uVar6 + 1;
          *(byte *)((int)puVar8 + uVar6 + 10) = bVar4;
          *(undefined1 *)((int)puVar8 + 0x20a) = 2;
          goto LAB_004016bc;
        case 2:
          uVar6 = uVar3 << 8 | *(ushort *)(puVar8 + 2);
          uVar3 = *(ushort *)(puVar8 + 0x83);
          *(ushort *)(puVar8 + 2) = uVar6;
          *(ushort *)(puVar8 + 0x83) = uVar3 + 1;
          *(byte *)((int)puVar8 + uVar3 + 10) = bVar4;
          if (uVar6 < 0x1f0) {
            *(undefined1 *)((int)puVar8 + 0x20a) = 3;
            goto LAB_004016bc;
          }
        default:
          *(undefined1 *)((int)puVar8 + 0x20a) = 0;
          goto LAB_004017a6;
        case 3:
          uVar3 = *(ushort *)(puVar8 + 0x83);
          uVar7 = uVar3 + 1;
          *(short *)(puVar8 + 0x83) = (short)uVar7;
          *(byte *)((int)puVar8 + uVar3 + 10) = bVar4;
          if ((uVar7 & 0xffff) == 0xe) {
            iVar2 = FUN_004019d0((undefined *)((int)puVar8 + 10),0xe);
            if (iVar2 == 0) {
              *(undefined1 *)((int)puVar8 + 0x20a) = 0;
              *(undefined2 *)(puVar8 + 0x83) = 0;
            }
            else {
              *(undefined1 *)((int)puVar8 + 0x20a) = 4;
            }
          }
          goto LAB_004016bc;
        case 4:
          uVar3 = *(ushort *)(puVar8 + 2);
          uVar7 = (uint)*(ushort *)(puVar8 + 0x83);
          if (uVar7 < uVar3 + 0x10) {
            *(short *)(puVar8 + 0x83) = (short)(uVar7 + 1);
            *(byte *)((int)puVar8 + uVar7 + 10) = bVar4;
            if ((uVar7 + 1 & 0xffff) < uVar3 + 0x10) goto LAB_004016bc;
          }
          *(undefined2 *)(puVar8 + 0x83) = 0;
          *(undefined1 *)((int)puVar8 + 0x20a) = 0;
          iVar2 = FUN_00401a54((undefined *)((int)puVar8 + 10));
          if (iVar2 == 0) goto LAB_004016bc;
          cVar5 = *(char *)(puVar8[1] + 7);
          if (cVar5 != '\x01') {
LAB_00401716:
            if (cVar5 == -1) goto LAB_0040171a;
            goto LAB_004016bc;
          }
          bVar4 = *(byte *)(puVar8[1] + 8);
          if ((bVar4 & 0xe0) != 0) goto LAB_004016bc;
          iVar2 = FUN_004063c0();
          if ((bVar4 & 0x1f) != *(byte *)(iVar2 + 8)) {
            cVar5 = *(char *)(puVar8[1] + 7);
            goto LAB_00401716;
          }
LAB_0040171a:
          FUN_00401900((undefined *)((int)puVar8 + 10),*(short *)(puVar8 + 2) + 0x10);
          iVar2 = FUN_00401f64(*puVar8);
          if (iVar2 == 0) goto LAB_0040172e;
        }
      } while( true );
    }
LAB_0040172e:
    bVar4 = *puVar1 + 1;
    uVar7 = (uint)bVar4;
    *puVar1 = bVar4;
    if (3 < uVar7) {
      return;
    }
  } while( true );
switchD_004016de_caseD_0:
  if (uVar3 == 0x5a) {
    *(undefined1 *)((int)puVar8 + 0x20a) = 1;
    uVar3 = *(ushort *)(puVar8 + 0x83);
    *(ushort *)(puVar8 + 0x83) = uVar3 + 1;
    *(undefined1 *)((int)puVar8 + uVar3 + 10) = 0x5a;
  }
  else {
LAB_004017a6:
    *(undefined2 *)(puVar8 + 0x83) = 0;
  }
  goto LAB_004016bc;
}


