/* 80335b3c FUN_80335b3c */

undefined4 FUN_80335b3c(char *param_1)

{
  undefined4 *puVar1;
  bool bVar2;
  char cVar3;
  undefined4 *puVar4;
  char *pcVar5;
  char *pcVar6;
  char cVar7;
  undefined4 *puVar8;
  
  puVar4 = &DAT_8035de44;
  puVar8 = &DAT_8035de44;
  do {
    if ((puVar4 == (undefined4 *)0x0) || ((undefined4 *)((int)&PTR_LAB_8035e780 + 3) < puVar4)) {
      FUN_8027b198(&DAT_802d46fc);
      FUN_8027b198(&DAT_802d4738,&DAT_802ec050,s_system_sockprotoname_802eab20 + 0x10);
      while( true ) {
        if (puVar8 == (undefined4 *)0x0) {
          return 1;
        }
        if ((undefined4 *)((int)&PTR_LAB_8035e780 + 3) < puVar8) break;
        puVar4 = puVar8 + 1;
        puVar1 = puVar8 + 2;
        puVar8 = puVar8 + 4;
        FUN_8027b198(&DAT_802d4738,*puVar4,*puVar1);
      }
      return 1;
    }
    pcVar5 = (char *)puVar4[1];
    if (pcVar5 != (char *)0x0) {
      cVar7 = *pcVar5;
      pcVar6 = param_1;
      do {
        cVar3 = *pcVar6;
        pcVar5 = pcVar5 + 1;
        pcVar6 = pcVar6 + 1;
        if (cVar3 != cVar7) goto LAB_80335ba4;
        bVar2 = cVar7 != '\0';
        cVar7 = *pcVar5;
      } while (bVar2);
      cVar7 = cVar3;
LAB_80335ba4:
      if (cVar7 == cVar3) {
        DAT_8030d240 = *puVar4;
        return 0;
      }
    }
    puVar4 = puVar4 + 4;
  } while( true );
}


