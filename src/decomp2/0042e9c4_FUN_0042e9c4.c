/* 0042e9c4 FUN_0042e9c4 */

int FUN_0042e9c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_0042e990();
  if (iVar1 == 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = atcab_read_encrypted(param_1,param_2,param_3,param_4);
    iVar1 = -(uint)(iVar1 != 0);
  }
  return iVar1;
}


