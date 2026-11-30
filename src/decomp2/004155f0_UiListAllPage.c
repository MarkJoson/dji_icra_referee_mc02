/* 004155f0 UiListAllPage */

void UiListAllPage(void)

{
  undefined4 *param2;
  int iVar1;
  undefined4 local_e8 [53];
  
  local_e8[0] = 0;
  param2 = DAT_0048aec0;
  while (param2 != (undefined4 *)0x0) {
    printf("NAME:%s ADDR:%x\r\n",(char *)*param2,(uint)param2);
    for (iVar1 = 0; iVar1 <= (int)(uint)*(byte *)((int)param2 + 5);
        iVar1 = (iVar1 + 1) * 0x1000000 >> 0x18) {
      if (param2[iVar1 + 0x25] != 0) {
        FUN_00415120(local_e8);
      }
      if (param2[iVar1 + 0x45] != 0) {
        FUN_00415120(local_e8);
      }
    }
    param2 = (undefined4 *)FUN_00415164(local_e8);
  }
  return;
}


