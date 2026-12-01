/* 80017250 FUN_80017250 */

void FUN_80017250(undefined4 param_1)

{
  int in_k0;
  
  if ((*(uint *)(in_k0 + 4) & 4) != 0) {
    return;
  }
  if ((*(uint *)(in_k0 + 4) & 2) == 0) {
    FUN_80021d04(param_1,param_1);
    return;
  }
  FUN_800170f4(1);
  return;
}


