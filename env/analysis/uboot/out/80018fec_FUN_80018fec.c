/* 80018fec FUN_80018fec */

undefined4 FUN_80018fec(byte *param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  int iVar5;
  int *piVar6;
  undefined1 *puVar7;
  undefined4 *puVar8;
  
  if ((PTR_DAT_8002ada4[*param_1] & 3) == 0) {
    uVar3 = 0xffffffff;
  }
  else {
    uVar1 = FUN_8002258c();
    iVar2 = FUN_800134dc(uVar1);
    if (iVar2 == 0) {
      puVar4 = (undefined1 *)FUN_80022514(uVar1,0x3d);
      puVar7 = (undefined1 *)0x1;
      if (puVar4 != (undefined1 *)0x0) {
        puVar7 = puVar4;
      }
      puVar4 = puVar7 + 1;
      *puVar7 = 0;
      iVar2 = DAT_8002abb4;
      for (puVar8 = *(undefined4 **)(DAT_8002abb4 + -0x4910); puVar8 != (undefined4 *)0x0;
          puVar8 = (undefined4 *)puVar8[4]) {
        iVar5 = FUN_80018654(*puVar8);
        if (iVar5 == 0) {
          iVar2 = FUN_80018654(puVar8[1],puVar4);
          uVar3 = 1;
          if (iVar2 == 0) goto LAB_800191a0;
          if (puVar8[3] != 0) {
            FUN_8001730c(DAT_8002abb4 + -0x6e04,uVar1);
            goto LAB_80019150;
          }
          if (1 < (int)puVar8[2]) {
            puVar8[2] = 1;
          }
          FUN_8001ccc4(puVar8[1]);
          uVar3 = FUN_8002258c(puVar4);
          puVar8[1] = uVar3;
          goto LAB_80019194;
        }
      }
      piVar6 = (int *)FUN_8001cf14(0x14,uVar1);
      if (piVar6 == (int *)0x0) {
        uVar3 = 0xffffffff;
      }
      else {
        iVar5 = FUN_8002258c(uVar1);
        *piVar6 = iVar5;
        if (iVar5 == 0) {
          FUN_8001ccc4(piVar6);
LAB_80019150:
          uVar3 = 0xffffffff;
        }
        else {
          iVar2 = *(int *)(iVar2 + -0x4910);
          iVar5 = FUN_8002258c(puVar4);
          piVar6[1] = iVar5;
          piVar6[4] = 0;
          piVar6[2] = 0;
          piVar6[3] = 0;
          while (*(int *)(iVar2 + 0x10) != 0) {
            iVar2 = *(int *)(iVar2 + 0x10);
          }
          *(int **)(iVar2 + 0x10) = piVar6;
LAB_80019194:
          uVar3 = 0;
        }
      }
LAB_800191a0:
      FUN_8001ccc4(uVar1);
    }
    else {
      FUN_8001730c(DAT_8002abb4 + -0x6e40);
      FUN_8001ccc4(uVar1);
      uVar3 = 0xffffffff;
    }
  }
  return uVar3;
}


