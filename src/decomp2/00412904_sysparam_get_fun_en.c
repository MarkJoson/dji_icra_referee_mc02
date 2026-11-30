/* 00412904 sysparam_get_fun_en */

bool sysparam_get_fun_en(uint param_1)

{
  return (1 << (param_1 & 0x1f) & DAT_0048a87c) != 0;
}


