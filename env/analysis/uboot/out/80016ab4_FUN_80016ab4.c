/* 80016ab4 FUN_80016ab4 */

undefined4 * FUN_80016ab4(char *param_1)

{
  char cVar1;
  char cVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined4 *puVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char cVar9;
  undefined4 *puVar10;
  int iVar11;
  
  iVar4 = FUN_80022514(param_1,0x2e);
  iVar11 = iVar4 - (int)param_1;
  if (iVar4 == 0) {
    iVar11 = FUN_80022544(param_1);
  }
  puVar3 = DAT_8002ad18;
  iVar4 = 0;
  puVar5 = (undefined4 *)PTR_PTR_8002ad14;
  puVar10 = (undefined4 *)PTR_PTR_8002ad14;
  do {
    if (puVar10 == puVar3) {
      if (iVar4 != 1) {
        puVar5 = (undefined4 *)0x0;
      }
      return puVar5;
    }
    pcVar7 = (char *)*puVar10;
    pcVar6 = param_1;
    iVar8 = iVar11;
    while( true ) {
      cVar1 = *pcVar6;
      cVar2 = *pcVar7;
      cVar9 = cVar2;
      if (iVar8 == 0) break;
      iVar8 = iVar8 + -1;
      pcVar6 = pcVar6 + 1;
      cVar9 = cVar1;
      if ((cVar2 != cVar1) || (pcVar7 = pcVar7 + 1, cVar9 = cVar2, cVar1 == '\0')) break;
    }
    if (cVar9 == cVar2) {
      iVar8 = FUN_80022544();
      iVar4 = iVar4 + 1;
      if (iVar11 == iVar8) {
        return puVar10;
      }
      puVar5 = puVar10;
      puVar10 = puVar10 + 6;
    }
    else {
      puVar10 = puVar10 + 6;
    }
  } while( true );
}


