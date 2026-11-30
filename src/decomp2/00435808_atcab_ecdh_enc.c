/* 00435808 atcab_ecdh_enc */

int atcab_ecdh_enc(short param_1,int param_2,char *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 local_20 [2];
  
  if (((param_2 == 0) || (param_3 == (char *)0x0)) || (param_4 == 0)) {
    iVar1 = 0xe2;
  }
  else {
    iVar1 = atcab_ecdh(param_1);
    if (iVar1 == 0) {
      local_20[0] = 0xffffffff;
      iVar2 = memcmp(local_20,param_3 + 0x12,4);
      if ((iVar2 == 0) && (*param_3 == '\0')) {
        iVar1 = atcab_read_enc(param_1 + 1,0,param_3,param_4);
        return iVar1;
      }
    }
  }
  return iVar1;
}


