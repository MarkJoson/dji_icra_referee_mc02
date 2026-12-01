/* 80013ce0 FUN_80013ce0 */

int FUN_80013ce0(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_428 [1024];
  undefined1 auStack_28 [4];
  undefined4 local_24;
  undefined4 local_1c;
  
  local_24 = 2;
  iVar1 = FUN_8001b5c4(auStack_28,&local_1c);
  iVar5 = 0;
  if (iVar1 == 0) {
    iVar1 = 0;
    while( true ) {
      iVar2 = FUN_8001b7b0(auStack_428,0x400,&local_1c);
      iVar4 = iVar5 + param_1;
      if (iVar2 < 1) break;
      iVar1 = iVar1 + iVar2;
      iVar5 = iVar5 + iVar2;
      FUN_80022634(iVar4,auStack_428,iVar2);
    }
  }
  else {
    FUN_80017250(DAT_8002abb4 + -0x7a50);
    uVar3 = FUN_8001bc98(local_1c);
    FUN_8001730c(DAT_8002abb4 + -0x67c4,uVar3);
    iVar1 = 0;
  }
  FUN_8001badc(&local_1c);
  FUN_8001bb54(0,PTR_LAB_8002abac + 0x3e30);
  return iVar1;
}


