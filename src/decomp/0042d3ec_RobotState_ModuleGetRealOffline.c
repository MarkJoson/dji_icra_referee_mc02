/* 0042d3ec RobotState_ModuleGetRealOffline */

void RobotState_ModuleGetRealOffline(char *param_1)

{
  uint extraout_v1;
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = DAT_00491e30 & ~DAT_00491e20;
  uVar3 = DAT_00491e34 & ~DAT_00491e24;
  *(uint *)(param_1 + 8) = uVar2;
  *(uint *)(param_1 + 0xc) = uVar3;
  *param_1 = '\0';
  iVar1 = 0;
  do {
    __lshrdi3(uVar2,uVar3,iVar1);
    if ((extraout_v1 & 1) != 0) {
      *param_1 = *param_1 + '\x01';
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x40);
  return;
}


