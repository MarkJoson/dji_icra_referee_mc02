/* 8001efd8 FUN_8001efd8 */

/* WARNING: Removing unreachable block (ram,0x8001ef70) */
/* WARNING: Removing unreachable block (ram,0x8001ef3c) */
/* WARNING: Removing unreachable block (ram,0x8001f01c) */
/* WARNING: Removing unreachable block (ram,0x8001eff0) */
/* WARNING: Removing unreachable block (ram,0x8001f004) */
/* WARNING: Removing unreachable block (ram,0x8001ef28) */
/* WARNING: Removing unreachable block (ram,0x8001ef5c) */
/* WARNING: Removing unreachable block (ram,0x8001efbc) */

void FUN_8001efd8(int param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_38 [48];
  
  iVar6 = param_1 / 0x15180;
  iVar5 = (param_1 % 0x15180) % 0xe10;
  param_2[2] = (param_1 % 0x15180) / 0xe10;
  param_2[1] = iVar5 / 0x3c;
  *param_2 = iVar5 % 0x3c;
  uVar1 = 0x7b2;
  do {
    if ((uVar1 & 3) == 0) {
      if (iVar6 < 0x16e) {
        param_2[5] = uVar1;
LAB_8001f06c:
        iVar5 = DAT_8002abb4;
        if ((uVar1 & 3) == 0) {
          *(undefined4 *)(DAT_8002abb4 + -0x5edc) = 0x1d;
        }
        iVar2 = 1;
        for (; iVar4 = *(int *)(iVar5 + iVar2 * 4 + -0x5ee4), iVar4 <= iVar6; iVar6 = iVar6 - iVar4)
        {
          iVar2 = iVar2 + 1;
        }
        *(undefined4 *)(iVar5 + -0x5edc) = 0x1c;
        param_2[4] = iVar2;
        param_2[3] = iVar6 + 1;
        iVar5 = FUN_80022634(auStack_38,*(int *)(DAT_8002ae50 + 0xbcfc) + 0x5be0,0x30,auStack_38,
                             DAT_8002ae50 + 0xbce0);
        uVar1 = param_2[5];
        iVar2 = uVar1 - 1;
        iVar6 = uVar1 + 2;
        if (-1 < iVar2) {
          iVar6 = iVar2;
        }
        uVar3 = 0;
        if (((uVar1 & 3) == 0) && (((int)uVar1 % 100 != 0 || ((int)uVar1 % 400 == 0)))) {
          uVar3 = param_2[4] < 3 ^ 1;
        }
        param_2[6] = (int)(uVar3 + iVar2 * 0x16d + ((iVar6 >> 2) - iVar2 / 100) + iVar2 / 400 +
                                   *(int *)(iVar5 + (param_2[4] + -1) * 4) + param_2[3]) % 7;
        return;
      }
      iVar5 = 0x16e;
    }
    else {
      if (iVar6 < 0x16d) {
        param_2[5] = uVar1;
        goto LAB_8001f06c;
      }
      iVar5 = 0x16d;
    }
    iVar6 = iVar6 - iVar5;
    uVar1 = uVar1 + 1;
  } while( true );
}


