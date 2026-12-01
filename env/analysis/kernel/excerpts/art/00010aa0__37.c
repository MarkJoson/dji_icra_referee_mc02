/* 00010aa0 _37 */

undefined4 _37(int param_1,int param_2,undefined1 *param_3,int param_4)

{
  byte bVar2;
  int iVar1;
  undefined1 uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  if (DAT_00013648 == 0) {
    return 0;
  }
  iVar6 = 0;
  do {
    if (param_4 <= iVar6) {
      iVar6 = FUN_00010000((&_1)[param_1 + 0xc],param_2,param_3,param_4);
      if (iVar6 == 0) {
        return 1;
      }
LAB_00010d04:
      printk("sysFlashConfigWrite: failed rc=%d\n",iVar6);
      return 0xffffffea;
    }
    bVar2 = FUN_000100b0(param_1,iVar6 + param_2);
    if ((~bVar2 & param_3[iVar6]) != 0) {
      iVar1 = __kmalloc(DAT_00013668 + DAT_0001366c + DAT_00013670,0xd0);
      if (iVar1 == 0) {
        printk("memory allocation fail\n");
        return 0xfffffffa;
      }
      for (iVar6 = 0; iVar6 < DAT_00013668; iVar6 = iVar6 + 1) {
        uVar3 = FUN_000100b0(0,iVar6);
        *(undefined1 *)(iVar1 + iVar6) = uVar3;
      }
      for (iVar6 = 0; iVar6 < DAT_0001366c; iVar6 = iVar6 + 1) {
        iVar7 = iVar6 + DAT_00013668;
        uVar3 = FUN_000100b0(1,iVar6);
        *(undefined1 *)(iVar1 + iVar7) = uVar3;
      }
      for (iVar6 = 0; iVar6 < DAT_00013670; iVar6 = iVar6 + 1) {
        iVar7 = DAT_00013668 + DAT_0001366c;
        uVar3 = FUN_000100b0(2,iVar6);
        *(undefined1 *)(iVar1 + iVar7 + iVar6) = uVar3;
      }
      iVar6 = 0;
      do {
        if (param_4 <= iVar6) {
          if (DAT_00013648 == 1) {
            (*DAT_00013678)((&_1)[param_1 + 0xc]);
          }
          iVar6 = FUN_00010000(DAT_00013650,0,iVar1,DAT_00013668 + DAT_0001366c + DAT_00013670);
          if (iVar6 == 0) {
            kfree(iVar1);
            return 1;
          }
          goto LAB_00010d04;
        }
        puVar4 = (undefined1 *)(iVar1 + param_2 + iVar6);
        if (param_1 == 0) {
          uVar3 = *param_3;
LAB_00010c4c:
          *puVar4 = uVar3;
        }
        else {
          if (param_1 == 1) {
            uVar3 = *param_3;
            iVar5 = iVar1 + iVar6 + param_2;
            iVar7 = DAT_00013668;
LAB_00010c48:
            puVar4 = (undefined1 *)(iVar5 + iVar7);
            goto LAB_00010c4c;
          }
          if (param_1 == 2) {
            uVar3 = *param_3;
            iVar5 = iVar1 + iVar6 + param_2 + DAT_00013668;
            iVar7 = DAT_0001366c;
            goto LAB_00010c48;
          }
        }
        iVar6 = iVar6 + 1;
        param_3 = param_3 + 1;
      } while( true );
    }
    iVar6 = iVar6 + 1;
  } while( true );
}


