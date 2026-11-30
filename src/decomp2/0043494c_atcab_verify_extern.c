/* 0043494c atcab_verify_extern */

int atcab_verify_extern(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar1 = 0xe2;
  }
  else {
    iVar1 = 0xe2;
    if (((param_1 != 0) && (param_3 != 0)) && (param_4 != 0)) {
      iVar1 = atcab_challenge();
      if (iVar1 == 0) {
        iVar2 = atcab_verify(2,4,param_2,param_3,0);
        *(bool *)param_4 = iVar2 == 0;
        if (iVar2 != 0xd1) {
          iVar1 = iVar2;
        }
      }
      atidle();
    }
  }
  return iVar1;
}


