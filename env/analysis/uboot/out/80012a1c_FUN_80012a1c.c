/* 80012a1c FUN_80012a1c */

int FUN_80012a1c(byte *param_1,int param_2)

{
  byte bVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  puVar2 = PTR_PTR_8002ac64;
  bVar1 = *param_1;
  while( true ) {
    uVar3 = (**(code **)puVar2)(param_2);
    if (bVar1 != uVar3) break;
    if (*param_1 == 0x3d) goto LAB_80012ac8;
    bVar1 = param_1[1];
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
  }
  if (*param_1 == 0) {
    iVar4 = (**(code **)PTR_PTR_8002ac64)(param_2);
    iVar5 = -1;
    if (iVar4 == 0x3d) {
LAB_80012ac8:
      iVar5 = param_2 + 1;
    }
  }
  else {
    iVar5 = -1;
  }
  return iVar5;
}


