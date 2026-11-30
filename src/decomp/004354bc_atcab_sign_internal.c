/* 004354bc atcab_sign_internal */

void atcab_sign_internal(undefined2 param_1,byte param_2,char param_3,undefined4 param_4)

{
  if (param_3 != '\0') {
    param_2 = param_2 | 0x40;
  }
  atcab_sign_base(param_2,param_1,param_4);
  return;
}


