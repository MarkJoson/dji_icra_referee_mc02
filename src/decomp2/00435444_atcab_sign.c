/* 00435444 atcab_sign */

void atcab_sign(undefined2 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = atcab_random(0);
  if ((iVar1 == 0) && (iVar1 = atcab_challenge(param_2), iVar1 == 0)) {
    atcab_sign_base(0x80,param_1,param_3);
    return;
  }
  return;
}


