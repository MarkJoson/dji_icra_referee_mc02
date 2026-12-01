/* 80019a7c FUN_80019a7c */

undefined4 FUN_80019a7c(char *param_1,undefined4 param_2)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  char *local_40;
  undefined4 local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  
  if (param_1 == (char *)0x0) {
    uVar3 = 1;
  }
  else {
    uVar3 = 1;
    if (*param_1 != '\0') {
      iVar1 = FUN_80022514(param_1,10);
      local_30 = DAT_8002abbc + -0x7948;
      local_34 = DAT_8002abbc + -0x7964;
      if ((iVar1 == 0) || (*(char *)(iVar1 + 1) != '\0')) {
        iVar1 = FUN_80022544(param_1);
        pcVar2 = (char *)FUN_800186d8(iVar1 + 2);
        FUN_80018630(pcVar2,param_1);
        FUN_80022490(pcVar2,DAT_8002abb4 + -0x7a50);
        local_3c = 1;
        local_38 = 1;
        local_40 = pcVar2;
        uVar3 = FUN_8001a648(&local_40,param_2);
        FUN_8001ccc4(pcVar2);
        return uVar3;
      }
      local_3c = 1;
      local_38 = 1;
      local_40 = param_1;
      uVar3 = FUN_8001a648(&local_40,param_2);
    }
  }
  return uVar3;
}


