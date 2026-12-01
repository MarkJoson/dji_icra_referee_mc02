/* 800162a8 FUN_800162a8 */

undefined4 FUN_800162a8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  
  bVar1 = true;
  iVar5 = DAT_8002abb4 + -0x72cc;
  for (iVar4 = 1; iVar4 < param_3; iVar4 = iVar4 + 1) {
    puVar3 = *(undefined1 **)(param_4 + iVar4 * 4);
    if (1 < iVar4) {
      FUN_80017204(0x20);
    }
    puVar2 = (undefined1 *)FUN_800226f8(puVar3,iVar5);
    if (puVar2 == (undefined1 *)0x0) {
      FUN_80017250(puVar3);
    }
    else {
      *puVar2 = 0;
      while( true ) {
        FUN_80017250(puVar3);
        *puVar2 = 0x5c;
        puVar3 = puVar2 + 2;
        puVar2 = (undefined1 *)FUN_800226f8(puVar3,iVar5);
        if (puVar2 == (undefined1 *)0x0) break;
        *puVar2 = 0;
      }
      FUN_80017250(puVar3);
      bVar1 = false;
    }
  }
  if (bVar1) {
    FUN_80017204(10);
  }
  return 0;
}


