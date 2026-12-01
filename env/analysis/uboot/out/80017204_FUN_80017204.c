/* 80017204 FUN_80017204 */

void FUN_80017204(char param_1)

{
  int in_k0;
  
  if ((*(uint *)(in_k0 + 4) & 4) != 0) {
    return;
  }
  if ((*(uint *)(in_k0 + 4) & 2) == 0) {
    FUN_80021c44((int)param_1);
    return;
  }
  FUN_800170b8(1);
  return;
}


