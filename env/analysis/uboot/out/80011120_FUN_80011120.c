/* 80011120 FUN_80011120 */

bool FUN_80011120(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  code *pcVar1;
  int iVar2;
  bool bVar3;
  
  if (param_3 < 2) {
    FUN_80016a80();
    bVar3 = true;
  }
  else {
    pcVar1 = (code *)FUN_80022c74(*(undefined4 *)(param_4 + 4),0,0x10);
    FUN_8001729c(DAT_8002abbc + 0x6f98,pcVar1);
    iVar2 = (*pcVar1)(param_3 + -1,param_4 + 4);
    bVar3 = iVar2 != 0;
    FUN_8001729c(DAT_8002abbc + 0x6fc0,iVar2);
  }
  return bVar3;
}


