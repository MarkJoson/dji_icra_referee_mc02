/* 0043697c atcab_sha_base */

undefined4 atcab_sha_base(undefined1 param_1,ushort param_2,int param_3)

{
  undefined4 uVar1;
  
  if ((param_2 == 0) || ((param_3 != 0 && (param_2 < 0x41)))) {
    uVar1 = FUN_00434068(param_1);
    return uVar1;
  }
  return 0xe2;
}


