/* 00412d6c FUN_00412d6c */

void FUN_00412d6c(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  ui_lang_set_dynamicy_str(param_2 + 0xf,1);
  uVar1 = sysparam_get_fun_en(2);
  ui_lang_load_dynamicy_str(uVar1);
  DAT_0048a8bc = 1;
  return;
}


