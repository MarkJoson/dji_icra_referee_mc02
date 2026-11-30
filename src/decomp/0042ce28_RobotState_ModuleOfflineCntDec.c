/* 0042ce28 RobotState_ModuleOfflineCntDec */

void RobotState_ModuleOfflineCntDec(code *param_1)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  
  puVar3 = &DAT_00491d60;
  iVar2 = 0;
  do {
    uVar1 = *puVar3;
    if (uVar1 < 2) {
      if (uVar1 != 0) {
        *puVar3 = 0;
        RobotState_ModuleOnlineDec(iVar2);
        if (param_1 != (code *)0x0) {
          (*param_1)(iVar2);
        }
      }
    }
    else {
      *puVar3 = uVar1 - 1;
    }
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 != 0x21);
  return;
}


