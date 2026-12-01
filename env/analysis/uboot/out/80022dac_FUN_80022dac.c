/* 80022dac FUN_80022dac */

int FUN_80022dac(byte *param_1,byte *param_2,uint *param_3)

{
  int iVar1;
  byte *pbVar2;
  byte bVar3;
  uint *puVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  byte *pbVar12;
  uint uVar13;
  
  iVar1 = DAT_8002abb4;
  pbVar12 = param_1;
LAB_80022e0c:
  bVar3 = *param_2;
  if (bVar3 == 0) {
    *pbVar12 = 0;
    return (int)pbVar12 - (int)param_1;
  }
  if (bVar3 == 0x25) {
    uVar13 = 0;
    do {
      while( true ) {
        iVar5 = (int)(char)param_2[1];
        pbVar2 = param_2 + 1;
        if (iVar5 != 0x2b) break;
        uVar13 = uVar13 | 4;
        param_2 = pbVar2;
      }
      if (iVar5 < 0x2c) {
        if (iVar5 == 0x20) {
          uVar13 = uVar13 | 8;
        }
        else {
          if (iVar5 != 0x23) goto LAB_80022e94;
          uVar13 = uVar13 | 0x20;
        }
      }
      else if (iVar5 == 0x2d) {
        uVar13 = uVar13 | 0x10;
      }
      else {
        if (iVar5 != 0x30) goto LAB_80022e94;
        uVar13 = uVar13 | 1;
      }
      param_2 = pbVar2;
    } while( true );
  }
  *pbVar12 = bVar3;
  goto LAB_800231d4;
LAB_80022e94:
  if ((iVar5 - 0x30U & 0xff) < 10) {
    uVar9 = 0;
    while( true ) {
      bVar3 = *pbVar2;
      if (9 < ((int)(char)bVar3 - 0x30U & 0xff)) break;
      pbVar2 = pbVar2 + 1;
      uVar9 = (uVar9 * 10 + (int)(char)bVar3) - 0x30;
    }
  }
  else {
    uVar9 = 0xffffffff;
    if (iVar5 == 0x2a) {
      pbVar2 = param_2 + 2;
      uVar9 = *param_3;
      param_3 = param_3 + 1;
      if ((int)uVar9 < 0) {
        uVar9 = -uVar9;
        uVar13 = uVar13 | 0x10;
      }
    }
  }
  if (*pbVar2 == 0x2e) {
    param_2 = pbVar2 + 1;
    uVar11 = 0;
    if (((int)(char)pbVar2[1] - 0x30U & 0xff) < 10) {
      while( true ) {
        bVar3 = *param_2;
        if (9 < ((int)(char)bVar3 - 0x30U & 0xff)) break;
        param_2 = param_2 + 1;
        uVar11 = (uVar11 * 10 + (int)(char)bVar3) - 0x30;
      }
LAB_80022f64:
      if ((int)uVar11 < 0) {
        uVar11 = 0;
      }
      goto LAB_80022f74;
    }
    if ((char)pbVar2[1] == 0x2a) {
      param_2 = pbVar2 + 2;
      uVar11 = *param_3;
      param_3 = param_3 + 1;
      goto LAB_80022f64;
    }
    bVar3 = *param_2;
  }
  else {
    uVar11 = 0xffffffff;
    param_2 = pbVar2;
LAB_80022f74:
    bVar3 = *param_2;
  }
  if (((bVar3 & 0xfb) == 0x68) || (bVar6 = 0xff, bVar3 == 0x71)) {
    param_2 = param_2 + 1;
    bVar6 = bVar3;
  }
  bVar3 = *param_2;
  if (bVar3 == 0x6e) {
    puVar4 = param_3 + 1;
    *(int *)*param_3 = (int)pbVar12 - (int)param_1;
    goto LAB_8002326c;
  }
  if ((char)bVar3 < 'o') {
    if (bVar3 == 99) {
      if ((uVar13 & 0x10) == 0) {
        uVar13 = uVar9;
        pbVar2 = pbVar12;
        while( true ) {
          uVar13 = uVar13 - 1;
          if ((int)uVar13 < 1) break;
          *pbVar2 = 0x20;
          pbVar2 = pbVar2 + 1;
        }
        iVar10 = uVar9 - 1;
        iVar5 = 0;
        if (-1 < iVar10) {
          iVar5 = iVar10;
        }
        pbVar12 = pbVar12 + iVar5;
        uVar9 = iVar10 - iVar5;
      }
      puVar4 = param_3 + 1;
      *pbVar12 = (byte)*param_3;
      uVar13 = uVar9;
      pbVar2 = pbVar12 + 1;
      while( true ) {
        uVar13 = uVar13 - 1;
        iVar5 = uVar9 - 1;
        if ((int)uVar13 < 1) break;
        *pbVar2 = 0x20;
        pbVar2 = pbVar2 + 1;
      }
      if (iVar5 < 0) {
        iVar5 = 0;
      }
      pbVar12 = pbVar12 + 1 + iVar5;
      goto LAB_8002326c;
    }
    if ((char)bVar3 < 'd') {
      if (bVar3 == 0x25) {
        *pbVar12 = 0x25;
LAB_800231d4:
        pbVar12 = pbVar12 + 1;
        puVar4 = param_3;
        goto LAB_8002326c;
      }
      uVar13 = uVar13 | 0x40;
      if (bVar3 == 0x58) {
        uVar8 = 0x10;
        goto LAB_80023210;
      }
LAB_800231e8:
      *pbVar12 = 0x25;
      puVar4 = param_3;
      if (*param_2 == 0) {
        pbVar12 = pbVar12 + 1;
        param_2 = param_2 + -1;
      }
      else {
        pbVar12[1] = *param_2;
        pbVar12 = pbVar12 + 2;
      }
      goto LAB_8002326c;
    }
    if (bVar3 == 100) {
      uVar13 = uVar13 | 2;
    }
    else {
      if (bVar3 != 0x69) goto LAB_800231e8;
      uVar13 = uVar13 | 2;
    }
LAB_8002320c:
    uVar8 = 10;
    goto LAB_80023210;
  }
  puVar4 = param_3 + 1;
  if (bVar3 == 0x73) {
    uVar7 = *param_3;
    if (*param_3 == 0) {
      uVar7 = iVar1 - 0x661c;
    }
    iVar5 = FUN_80022564(uVar7,uVar11);
    uVar11 = uVar9;
    if ((uVar13 & 0x10) == 0) {
      while( true ) {
        uVar9 = uVar11 - 1;
        iVar10 = 0;
        if ((int)uVar11 <= iVar5) break;
        *pbVar12 = 0x20;
        uVar11 = uVar9;
        pbVar12 = pbVar12 + 1;
      }
    }
    else {
      iVar10 = 0;
    }
    for (; iVar10 < iVar5; iVar10 = iVar10 + 1) {
      pbVar12[iVar10] = *(byte *)(uVar7 + iVar10);
    }
    iVar10 = 0;
    if (-1 < iVar5) {
      iVar10 = iVar5;
    }
    pbVar2 = pbVar12 + iVar10;
    for (pbVar12 = pbVar2; iVar5 < (int)(pbVar2 + (uVar9 - (int)pbVar12)); pbVar12 = pbVar12 + 1) {
      *pbVar12 = 0x20;
    }
    goto LAB_8002326c;
  }
  if ((char)bVar3 < 't') {
    uVar8 = 8;
    if (bVar3 == 0x6f) goto LAB_80023210;
    if (bVar3 != 0x70) goto LAB_800231e8;
    if (uVar9 == 0xffffffff) {
      uVar13 = uVar13 | 1;
      uVar9 = 8;
    }
    uVar7 = *param_3;
    uVar8 = 0x10;
  }
  else {
    if (bVar3 == 0x75) goto LAB_8002320c;
    uVar8 = 0x10;
    if (bVar3 != 0x78) goto LAB_800231e8;
LAB_80023210:
    if ((bVar6 == 0x6c) || (bVar6 != 0x68)) {
      uVar7 = *param_3;
    }
    else {
      uVar7 = (uint)(ushort)*param_3;
      if ((uVar13 & 2) != 0) {
        uVar7 = (int)(short)(ushort)*param_3;
      }
    }
  }
  pbVar12 = (byte *)FUN_800229f0(pbVar12,uVar7,uVar8,uVar9,uVar11,uVar13);
  puVar4 = param_3 + 1;
LAB_8002326c:
  param_2 = param_2 + 1;
  param_3 = puVar4;
  goto LAB_80022e0c;
}


