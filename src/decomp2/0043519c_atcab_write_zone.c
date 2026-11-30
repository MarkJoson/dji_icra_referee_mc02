/* 0043519c atcab_write_zone */

undefined4
atcab_write_zone(undefined1 param_1,undefined2 param_2,undefined1 param_3,undefined1 param_4,
                int param_5,char param_6)

{
  undefined4 uVar1;
  
  if ((param_5 == 0) || ((param_6 != '\x04' && (param_6 != ' ')))) {
    return 0xe2;
  }
  uVar1 = FUN_00435138(param_1,param_2,param_3,param_4);
  return uVar1;
}


