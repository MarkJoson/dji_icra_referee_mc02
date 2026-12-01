/* 8001e7d4 FUN_8001e7d4 */

void FUN_8001e7d4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  undefined4 *puVar9;
  code *pcVar10;
  int *in_k0;
  char local_30 [20];
  
  pcVar4 = (char *)FUN_800134dc(DAT_8002abbc + 0x6c10);
  iVar1 = DAT_8002abb4;
  puVar9 = (undefined4 *)(*(uint *)(*in_k0 + 0x14) & 0x1fffffff | 0xa0000000);
  *(undefined4 *)(DAT_8002abb4 + -0x4360) = 1;
  iVar2 = DAT_8002abb4;
  *(undefined4 **)(DAT_8002abb4 + -0x4368) = puVar9;
  *puVar9 = 0;
  iVar5 = FUN_800226f8(pcVar4,DAT_8002abb4 + -0x6a24);
  puVar9 = puVar9 + 0x200;
  if (iVar5 == 0) {
    local_30[0] = '\x01';
  }
  else {
    local_30[0] = '\0';
  }
  do {
    if (((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) || (0x1ff < *(int *)(iVar1 + -0x4360))) {
      if (local_30[0] != '\0') {
        FUN_800232a8(local_30,DAT_8002abb4 + -0x6a1c,(uint)in_k0[4] >> 0x14);
        iVar5 = FUN_80022544(local_30);
        FUN_80022634(puVar9,local_30,iVar5 + 1);
        iVar5 = *(int *)(iVar1 + -0x4360);
        *(undefined4 **)(*(int *)(iVar2 + -0x4368) + iVar5 * 4) = puVar9;
        *(int *)(iVar1 + -0x4360) = iVar5 + 1;
        iVar5 = FUN_80022544(local_30);
        puVar9 = (undefined4 *)((int)puVar9 + iVar5 + 1);
      }
      iVar5 = DAT_8002abb4;
      puVar9 = (undefined4 *)((int)puVar9 + 0xfU & 0xfffffff0);
      *(undefined4 **)(DAT_8002abb4 + -0x436c) = puVar9;
      *puVar9 = 0;
      *(undefined4 **)(DAT_8002abb4 + -0x4370) = puVar9 + 0x200;
      *(undefined4 *)(DAT_8002abb4 + -0x4364) = 0;
      FUN_800232a8(local_30,DAT_8002abb4 + -0x6a10,(uint)in_k0[4] >> 0x14);
      FUN_8001e674(DAT_8002abb4 + -0x6a0c,local_30);
      iVar3 = DAT_8002abbc;
      FUN_800232a8(local_30,DAT_8002abbc + 0x7fa8,*(undefined4 *)(*in_k0 + 0x20));
      FUN_8001e674(DAT_8002abb4 + -0x6a04,local_30);
      FUN_800232a8(local_30,iVar3 + 0x7fa8,*(undefined4 *)(*in_k0 + 0x24));
      FUN_8001e674(DAT_8002abb4 + -0x69f8,local_30);
      FUN_8001729c(DAT_8002abb4 + -0x69ec);
      FUN_8001e7b8();
      iVar8 = FUN_800134dc(DAT_8002abb4 + -0x69d4);
      iVar3 = DAT_8002abe0;
      if (iVar8 == 0) {
        pcVar10 = *(code **)(DAT_8002abe0 + 0x14);
      }
      else {
        iVar8 = FUN_80022d58(iVar8,0,10);
        if (0 < iVar8) {
          (**(code **)(iVar3 + 0x14))
                    (*(undefined4 *)(iVar1 + -0x4360),*(undefined4 *)(iVar2 + -0x4368),in_k0[4],
                     *(uint *)(*in_k0 + 0x24) >> 0x14);
          return;
        }
        pcVar10 = *(code **)(iVar3 + 0x14);
      }
      (*pcVar10)(*(undefined4 *)(iVar1 + -0x4360),*(undefined4 *)(iVar2 + -0x4368),
                 *(undefined4 *)(iVar5 + -0x436c));
      return;
    }
    pcVar6 = (char *)FUN_80022514(pcVar4,0x22);
    pcVar7 = pcVar4;
    while (pcVar7 = (char *)FUN_80022514(pcVar7,0x20), pcVar7 != (char *)0x0) {
      if ((pcVar6 == (char *)0x0) || (pcVar7 <= pcVar6)) goto LAB_8001e8e4;
      iVar5 = FUN_80022514(pcVar6 + 1,0x22);
      if (iVar5 == 0) break;
      pcVar7 = (char *)(iVar5 + 1);
      pcVar6 = (char *)FUN_80022514(pcVar7,0x22);
    }
    iVar5 = FUN_80022544(pcVar4);
    pcVar7 = pcVar4 + iVar5;
LAB_8001e8e4:
    *(undefined4 **)(*(int *)(iVar2 + -0x4368) + *(int *)(iVar1 + -0x4360) * 4) = puVar9;
    iVar5 = (int)pcVar7 - (int)pcVar4;
    FUN_80022634(puVar9,pcVar4,iVar5);
    *(undefined1 *)((int)puVar9 + iVar5) = 0;
    puVar9 = (undefined4 *)((int)puVar9 + iVar5 + 1);
    *(int *)(iVar1 + -0x4360) = *(int *)(iVar1 + -0x4360) + 1;
    pcVar4 = pcVar7 + (*pcVar7 != '\0');
  } while( true );
}


