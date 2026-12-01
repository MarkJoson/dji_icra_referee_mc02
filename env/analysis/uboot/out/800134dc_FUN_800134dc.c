/* 800134dc FUN_800134dc */

undefined4 FUN_800134dc(undefined4 param_1)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  code *pcVar8;
  
  puVar2 = PTR_PTR_8002ac64;
  iVar7 = 0;
  do {
    iVar4 = (**(code **)puVar2)(iVar7);
    puVar3 = PTR_PTR_8002ac64;
    if (iVar4 == 0) {
      return 0;
    }
    pcVar8 = *(code **)PTR_PTR_8002ac64;
    iVar4 = iVar7;
    while( true ) {
      iVar5 = (*pcVar8)(iVar4);
      bVar1 = 0xffff < iVar4;
      if (iVar5 == 0) break;
      iVar4 = iVar4 + 1;
      if (bVar1) {
        return 0;
      }
      pcVar8 = *(code **)puVar3;
    }
    iVar5 = FUN_80012a1c(param_1,iVar7);
    iVar7 = iVar4 + 1;
    if (-1 < iVar5) {
      uVar6 = FUN_80017ba0(iVar5);
      return uVar6;
    }
  } while( true );
}


