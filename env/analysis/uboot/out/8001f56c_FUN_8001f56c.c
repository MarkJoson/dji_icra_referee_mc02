/* 8001f56c FUN_8001f56c */

/* WARNING: Removing unreachable block (ram,0x8001f600) */

void FUN_8001f56c(undefined1 param_1,char param_2,uint param_3,char param_4,byte param_5)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  bVar1 = false;
  iVar5 = param_5 - 1;
  do {
    if ((uint)param_5 <= (uVar4 & 0xff)) {
      return;
    }
    uVar2 = FUN_8001f41c(10,iVar5 - (uVar4 & 0xff) & 0xff);
    if (uVar2 == 0) {
      trap(7);
    }
    uVar2 = (param_3 / uVar2) % 10;
    if ((bVar1) || (iVar5 <= (int)uVar4)) {
LAB_8001f644:
      iVar3 = uVar2 + 0x30;
    }
    else {
      if (uVar2 != 0) {
        bVar1 = true;
        goto LAB_8001f644;
      }
      iVar3 = 0x20;
      if (param_4 != '\0') {
        iVar3 = 0x30;
      }
    }
    FUN_8001f44c(param_1,param_2,iVar3);
    uVar4 = uVar4 + 1;
    param_2 = param_2 + '\x01';
  } while( true );
}


