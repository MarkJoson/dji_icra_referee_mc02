/* 80016efc FUN_80016efc */

int FUN_80016efc(uint param_1,int param_2)

{
  int iVar1;
  int in_k0;
  
  if (param_2 == 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = -1;
    if (param_1 < 3) {
      iVar1 = 0;
      if ((*(code **)(param_2 + 0x18) == (code *)0x0) ||
         (iVar1 = (**(code **)(param_2 + 0x18))(), -1 < iVar1)) {
        *(int *)(DAT_8002ad20 + param_1 * 4) = param_2;
        if (param_1 == 0) {
          *(undefined4 *)(*(int *)(in_k0 + 0x20) + 4) = *(undefined4 *)(param_2 + 0x2c);
          *(undefined4 *)(*(int *)(in_k0 + 0x20) + 8) = *(undefined4 *)(param_2 + 0x28);
        }
        else if (param_1 == 1) {
          *(undefined4 *)(*(int *)(in_k0 + 0x20) + 0xc) = *(undefined4 *)(param_2 + 0x20);
          *(undefined4 *)(*(int *)(in_k0 + 0x20) + 0x10) = *(undefined4 *)(param_2 + 0x24);
          *(undefined **)(*(int *)(in_k0 + 0x20) + 0x14) = PTR_FUN_8002abc0;
        }
      }
    }
  }
  return iVar1;
}


