/* 80012670 FUN_80012670 */

undefined4 FUN_80012670(int param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  
  pcVar6 = (code *)PTR_FUN_8002abec;
  if (param_3 == 4) {
    iVar1 = FUN_80011ee8(*param_4,4);
    if (iVar1 < 0) {
      return 1;
    }
    puVar2 = (undefined4 *)FUN_80022c74(param_4[1],0,0x10);
    puVar3 = (undefined4 *)FUN_80022c74(param_4[2],0,0x10);
    iVar4 = FUN_80022c74(param_4[3],0,0x10);
    if (iVar4 == 0) {
      param_1 = DAT_8002abbc + 0x75c4;
      pcVar6 = (code *)PTR_FUN_8002abf8;
    }
    else {
      iVar5 = FUN_80017d74(puVar3);
      if (iVar5 == 0) {
        while (iVar4 = iVar4 + -1, iVar4 != -1) {
          if (iVar1 == 4) {
            *puVar3 = *puVar2;
          }
          else if (iVar1 == 2) {
            *(undefined2 *)puVar3 = *(undefined2 *)puVar2;
          }
          else {
            *(undefined1 *)puVar3 = *(undefined1 *)puVar2;
          }
          puVar2 = (undefined4 *)((int)puVar2 + iVar1);
          puVar3 = (undefined4 *)((int)puVar3 + iVar1);
        }
        return 0;
      }
      FUN_80017250(DAT_8002abbc + 0x75d4);
      param_1 = FUN_80017dc8(puVar2,puVar3,iVar4 * iVar1);
      if (param_1 == 0) {
        FUN_80017250(DAT_8002abbc + 0x75ec);
        return 0;
      }
      pcVar6 = (code *)PTR_FUN_8002ac4c;
    }
  }
  (*pcVar6)(param_1);
  return 1;
}


