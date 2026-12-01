/* 80329670 FUN_80329670 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80329670(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char cVar7;
  char *pcVar8;
  char *pcVar9;
  uint *puVar10;
  undefined1 auStack_40 [36];
  
  iVar4 = FUN_8033e00c();
  if (iVar4 != 0) {
    if (*(int *)(iVar4 + 4) == 0x640) {
      pcVar8 = s_WP543_802d0964;
LAB_803296d8:
      FUN_803294cc(s_board_802d095c,pcVar8);
      FUN_80230994(auStack_40,0x20,s__02x__02x__02x__02x__02x__02x_802d0994,
                   *(undefined1 *)(iVar4 + 0x10),*(undefined1 *)(iVar4 + 0x11),
                   *(undefined1 *)(iVar4 + 0x12),*(undefined1 *)(iVar4 + 0x13),
                   *(undefined1 *)(iVar4 + 0x14),*(undefined1 *)(iVar4 + 0x15));
      FUN_803294cc(s_ethaddr_802d09b4,auStack_40);
      FUN_80329434();
      return;
    }
    if (*(int *)(iVar4 + 4) == 0x672) {
      pcVar8 = s_WPE72_802d096c;
      goto LAB_803296d8;
    }
    FUN_8027b198(&DAT_802d0974);
  }
  puVar10 = _DAT_80385820;
  iVar4 = _DAT_8038581c;
  iVar5 = FUN_80329434();
  if ((iVar5 == 0) && (((uint)puVar10 & 0xdfffffff) + 0x7fffffff < 0x7ffffff)) {
    for (iVar5 = 0; iVar5 < iVar4; iVar5 = iVar5 + 1) {
      if ((*puVar10 & 0xdfffffff) + 0x7fffffff < 0x7ffffff) {
        FUN_8023c6e4(&DAT_80356838,s_set_mode__802d6fb8 + 0x10,0x1000);
        FUN_8023c6e4(&DAT_80356838,*puVar10,0x1000);
      }
      puVar10 = puVar10 + 1;
    }
  }
  uVar3 = _DAT_80385824;
  iVar4 = FUN_8023cc0c(&DAT_80356838,s_ethaddr__802d09bc);
  if ((iVar4 == 0) && (iVar4 = FUN_80329518(uVar3,s_ethaddr_802d09b4), iVar4 != 0)) {
    FUN_803294cc(s_ethaddr_802d09b4,iVar4);
  }
  iVar4 = FUN_8023cc0c(&DAT_80356838,s_board__802d09c8);
  if ((iVar4 != 0) || (pcVar8 = (char *)FUN_80329518(uVar3,s_board_802d095c), pcVar8 == (char *)0x0)
     ) goto LAB_80329920;
  pcVar9 = s_RouterStation_802d09d0;
  cVar7 = *pcVar8;
  pcVar6 = pcVar8;
  do {
    cVar2 = *pcVar9;
    pcVar6 = pcVar6 + 1;
    pcVar9 = pcVar9 + 1;
    if (cVar2 != cVar7) goto LAB_8032988c;
    bVar1 = cVar7 != '\0';
    cVar7 = *pcVar6;
  } while (bVar1);
  cVar7 = cVar2;
LAB_8032988c:
  if (cVar7 == cVar2) {
LAB_803298cc:
    pcVar8 = &DAT_802d0948;
  }
  else {
    pcVar9 = s_Ubiquiti_AR71xx_based_board_802d09e0;
    cVar7 = *pcVar8;
    pcVar6 = pcVar8;
    do {
      cVar2 = *pcVar9;
      pcVar6 = pcVar6 + 1;
      pcVar9 = pcVar9 + 1;
      if (cVar2 != cVar7) goto LAB_803298c0;
      bVar1 = cVar7 != '\0';
      cVar7 = *pcVar6;
    } while (bVar1);
    cVar7 = cVar2;
LAB_803298c0:
    if (cVar7 == cVar2) goto LAB_803298cc;
  }
  pcVar9 = s_RouterStation_PRO_802d09fc;
  cVar7 = *pcVar8;
  pcVar6 = pcVar8;
  do {
    cVar2 = *pcVar9;
    pcVar6 = pcVar6 + 1;
    pcVar9 = pcVar9 + 1;
    if (cVar2 != cVar7) goto LAB_80329900;
    bVar1 = cVar7 != '\0';
    cVar7 = *pcVar6;
  } while (bVar1);
  cVar7 = cVar2;
LAB_80329900:
  if (cVar7 == cVar2) {
    pcVar8 = s_UBNT_RSPRO_802d0950;
  }
  FUN_803294cc(s_board_802d095c,pcVar8);
LAB_80329920:
  iVar4 = FUN_8023cc0c(&DAT_80356838,s_board_750Gr3_802d0a10);
  if ((((iVar4 != 0) || (iVar4 = FUN_8023cc0c(&DAT_80356838,s_board_951G_802d0a30), iVar4 != 0)) ||
      (iVar4 = FUN_8023cc0c(&DAT_80356838,s_board_2011L_802d0a3c), iVar4 != 0)) ||
     (iVar4 = FUN_8023cc0c(&DAT_80356838,s_board_711Gr100_802d0a48), iVar4 != 0)) {
    FUN_803294cc(&DAT_802d00e8,s_ttyS0_115200_802d0a20);
  }
  return;
}


