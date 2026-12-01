/* 80012530 FUN_80012530 */

undefined4 FUN_80012530(undefined4 param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  if (param_3 - 3U < 2) {
    iVar2 = FUN_80011ee8(*param_4,4);
    if (iVar2 < 1) {
      uVar1 = 1;
    }
    else {
      puVar3 = (undefined4 *)FUN_80022c74(param_4[1],0,0x10);
      uVar1 = FUN_80022c74(param_4[2],0,0x10);
      iVar4 = 1;
      if (param_3 == 4) {
        iVar4 = FUN_80022c74(param_4[3],0,0x10);
      }
      while (iVar4 = iVar4 + -1, iVar4 != -1) {
        if (iVar2 == 4) {
          *puVar3 = uVar1;
        }
        else if (iVar2 == 2) {
          *(short *)puVar3 = (short)uVar1;
        }
        else {
          *(char *)puVar3 = (char)uVar1;
        }
        puVar3 = (undefined4 *)((int)puVar3 + iVar2);
      }
      uVar1 = 0;
    }
  }
  else {
    FUN_80016a80();
    uVar1 = 1;
  }
  return uVar1;
}


