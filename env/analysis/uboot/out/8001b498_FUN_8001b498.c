/* 8001b498 FUN_8001b498 */

undefined4 FUN_8001b498(byte *param_1,int *param_2,undefined4 *param_3,char *param_4)

{
  char cVar1;
  bool bVar2;
  byte bVar5;
  uint uVar3;
  int iVar4;
  uint uVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  byte *pbVar10;
  
  for (; iVar9 = 0, *param_1 == 0x20; param_1 = param_1 + 1) {
  }
  iVar8 = 10;
  bVar2 = true;
  do {
    if (*param_1 == 0) goto LAB_8001b5a4;
    pbVar10 = param_1 + 1;
    pbVar7 = param_1;
    if (bVar2) {
      if (*param_1 == 0x30) {
        bVar5 = param_1[1];
        if (bVar5 - 0x41 < 0x1a) {
          bVar5 = bVar5 + 0x20;
        }
        pbVar10 = param_1 + 1;
        if (bVar5 == 0x78) {
          pbVar7 = param_1 + 2;
          iVar8 = 0x10;
          pbVar10 = param_1 + 3;
        }
        goto LAB_8001b514;
      }
      bVar5 = *param_1;
      param_1 = pbVar10;
    }
    else {
LAB_8001b514:
      bVar5 = *pbVar7;
      param_1 = pbVar10;
    }
    uVar6 = (uint)(char)bVar5;
    uVar3 = (uint)bVar5;
    if (9 < uVar3 - 0x30) {
      if ((uVar6 & 0xdf) - 0x41 < 6) {
        if (uVar3 - 0x61 < 6) {
          iVar4 = uVar6 - 0x57;
        }
        else {
          iVar4 = 0;
          if (5 < uVar3 - 0x41) goto LAB_8001b570;
          iVar4 = uVar6 - 0x37;
        }
        if (iVar4 < iVar8) goto LAB_8001b570;
      }
      if (param_4 == (char *)0x0) {
        return 0;
      }
      do {
        cVar1 = *param_4;
        if ((int)cVar1 == 0) {
          return 0;
        }
        param_4 = param_4 + 1;
      } while (uVar6 != (int)cVar1);
LAB_8001b5a4:
      *param_2 = iVar9;
      if (param_3 != (undefined4 *)0x0) {
        *param_3 = param_1;
      }
      return 1;
    }
    iVar4 = uVar6 - 0x30;
LAB_8001b570:
    iVar9 = iVar8 * iVar9 + iVar4;
    bVar2 = false;
  } while( true );
}


