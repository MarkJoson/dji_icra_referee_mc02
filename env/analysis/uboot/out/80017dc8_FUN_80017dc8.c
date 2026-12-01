/* 80017dc8 FUN_80017dc8 */

int FUN_80017dc8(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = FUN_80017d74(param_2);
  uVar2 = FUN_80017d74((param_3 - 1) + param_2);
  if (param_3 == 0) {
LAB_80017e40:
    iVar3 = 0;
  }
  else if (uVar1 == 0) {
    iVar3 = 8;
  }
  else if (uVar2 == 0) {
    iVar3 = 8;
  }
  else {
    for (; uVar1 <= uVar2; uVar1 = uVar1 + 0x4020) {
      if (param_3 == 0) goto LAB_80017e40;
      uVar4 = (*(int *)(uVar1 + 0xc) + *(int *)(uVar1 + 0x20)) - param_2;
      if (param_3 < uVar4) {
        uVar4 = param_3;
      }
      iVar3 = FUN_8001fff4(uVar1,param_1,param_2,uVar4);
      param_3 = param_3 - uVar4;
      if (iVar3 != 0) {
        return iVar3;
      }
      param_2 = param_2 + uVar4;
      param_1 = param_1 + uVar4;
    }
    iVar3 = 0;
  }
  return iVar3;
}


