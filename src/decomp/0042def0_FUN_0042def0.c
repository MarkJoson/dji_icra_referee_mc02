/* 0042def0 FUN_0042def0 */

void FUN_0042def0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  uVar3 = 0;
  do {
    iVar1 = sprintf((char *)(param_1 + uVar3),"%x",(uint)*(byte *)(param_2 + iVar2));
    iVar2 = iVar2 + 1;
    uVar3 = uVar3 + iVar1 & 0xffff;
  } while (iVar2 != 0xc);
  return;
}


