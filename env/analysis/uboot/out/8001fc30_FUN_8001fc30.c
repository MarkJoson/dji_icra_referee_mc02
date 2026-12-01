/* 8001fc30 FUN_8001fc30 */

undefined4 FUN_8001fc30(void)

{
  ushort uVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18 [12];
  
  iVar3 = FUN_80021274(0);
  if (iVar3 == 0) {
    FUN_8001730c(DAT_8002abb4 + -0x69b4,1);
    uVar4 = 0;
  }
  else {
    uVar4 = FUN_80017cc0(iVar3);
    puVar2 = DAT_8002ac0c;
    *DAT_8002ac0c = uVar4;
    puVar2[2] = iVar3;
    puVar2[5] = 0;
    iVar6 = 0;
    do {
      if (iVar6 == *(int *)PTR_DAT_8002ae74) {
        iVar6 = FUN_80020f64(0,&local_1c,&local_20,local_18);
        if (iVar6 == 0) {
          puVar2[3] = local_1c;
          puVar2[4] = local_20;
          *(undefined1 *)(puVar2 + 7) = local_18[0];
          FUN_800173a4(DAT_8002abb4 + -0x6974,1,iVar3);
          FUN_8001729c(DAT_8002abb4 + -0x6938);
          iVar3 = DAT_8002abb4;
          FUN_800223a0(local_1c,DAT_8002abb4 + -0x7a50);
          FUN_8001729c(DAT_8002abb4 + -0x6904);
          FUN_800223a0(local_20,iVar3 + -0x7a50);
          FUN_8001729c(DAT_8002abb4 + -0x68e8,local_18[0]);
        }
        else {
          puVar2[3] = 0x1000000;
          FUN_8001730c(DAT_8002abb4 + -0x68c4,1,iVar3);
          FUN_800223a0(puVar2[3],DAT_8002abb4 + -0x72d0);
          puVar2[4] = 0x10000;
          *(undefined1 *)(puVar2 + 7) = 0xd8;
          puVar2[2] = 0x111111;
        }
        *(undefined2 *)(puVar2 + 6) = 0x100;
        puVar2[1] = DAT_8002abb4 + -0x6860;
        if (puVar2[4] == 0) {
          trap(7);
        }
        *(short *)((int)puVar2 + 0x1a) = (short)((uint)puVar2[3] / (uint)puVar2[4]);
        goto LAB_8001fe28;
      }
      puVar5 = (undefined4 *)(PTR_PTR_8002ae78 + iVar6 * 0x14);
      iVar6 = iVar6 + 1;
    } while (iVar3 != puVar5[1]);
    puVar2[1] = *puVar5;
    uVar8 = puVar5[2];
    puVar2[3] = uVar8;
    uVar7 = puVar5[3];
    puVar2[4] = uVar7;
    *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(puVar5 + 4);
    *(undefined1 *)(puVar2 + 7) = *(undefined1 *)((int)puVar5 + 0x12);
    if (uVar7 == 0) {
      trap(7);
    }
    *(short *)((int)puVar2 + 0x1a) = (short)(uVar8 / uVar7);
LAB_8001fe28:
    uVar1 = *(ushort *)((int)puVar2 + 0x1a);
    for (uVar7 = 0; uVar7 < uVar1; uVar7 = uVar7 + 1) {
      puVar2[uVar7 + 8] = uVar7 * puVar2[4] + -0x61000000;
    }
    uVar4 = puVar2[3];
  }
  return uVar4;
}


