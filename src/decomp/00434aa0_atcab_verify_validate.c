/* 00434aa0 atcab_verify_validate */

int atcab_verify_validate(ushort param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = 0xe2;
  if ((((param_1 < 0x10) && (param_2 != 0)) && (param_3 != 0)) && (param_4 != 0)) {
    iVar1 = atcab_verify(3,param_1,param_2,0,param_3);
    *(bool *)param_4 = iVar1 == 0;
    if (iVar1 == 0xd1) {
      iVar1 = 0;
    }
  }
  return iVar1;
}


