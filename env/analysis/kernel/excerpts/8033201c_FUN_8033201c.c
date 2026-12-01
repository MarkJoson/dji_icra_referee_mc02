/* 8033201c FUN_8033201c */

void FUN_8033201c(void)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  int iVar5;
  int iVar4;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  char local_38 [32];
  undefined1 local_18 [12];
  
  FUN_801446dc(local_18,1);
  DAT_803252e4 = local_18[0];
  FUN_801446dc(local_18,1);
  DAT_803252e5 = local_18[0];
  iVar3 = 0;
LAB_8033207c:
  iVar6 = iVar3;
  if (*(char *)(iVar3 + -0x40fe0000) != '\0') {
    while (bVar2 = 0xffff < iVar6, *(char *)(iVar6 + -0x40fe0000) != '\0') {
      iVar6 = iVar6 + 1;
      if (bVar2) goto LAB_80332188;
    }
    iVar5 = iVar3;
    do {
      iVar4 = iVar5 + 1;
      cVar1 = s_macaddr_802d27c0[iVar5 - iVar3];
      if (cVar1 != *(char *)(iVar5 + -0x40fe0000)) {
        if ((cVar1 != '\0') || (*(char *)(iVar5 + -0x40fe0000) != '=')) {
          iVar3 = iVar6 + 1;
          goto LAB_8033207c;
        }
        break;
      }
      iVar5 = iVar4;
    } while (cVar1 != '=');
    if (iVar4 != -1) {
      pcVar7 = local_38;
      iVar3 = 0;
      goto LAB_80332110;
    }
    iVar3 = iVar6 + 1;
    goto LAB_8033207c;
  }
  goto LAB_80332188;
  while( true ) {
    cVar1 = *(char *)(iVar3 + -0x40fe0000 + iVar4);
    pcVar8 = pcVar7 + 1;
    *pcVar7 = cVar1;
    pcVar7 = pcVar8;
    iVar3 = iVar6;
    if (cVar1 == '\0') break;
LAB_80332110:
    iVar6 = iVar3 + 1;
    if (iVar6 == 0x21) goto LAB_80332144;
  }
  if (iVar6 == 0x20) {
    *pcVar8 = '\0';
  }
LAB_80332144:
  FUN_8023a794(local_38,s__hhx__hhx__hhx__hhx__hhx__hhx_802d27d4,&DAT_803252e0,&DAT_803252e1,
               &DAT_803252e2,&DAT_803252e3,&DAT_803252e4,&DAT_803252e5);
LAB_80332188:
  FUN_8032c5e0();
  FUN_8032c1cc(&DAT_80318970);
  FUN_8027b198(s____del_eth0_802d27c8);
  FUN_8032ce64(0xbfff1000,&DAT_803252e0);
  return;
}


