/* 0044140c err_ret */

void err_ret(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int_u *piVar1;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  piVar1 = __errno_location();
  FUN_00441360(1,*piVar1,param_1,&local_res4);
  return;
}


