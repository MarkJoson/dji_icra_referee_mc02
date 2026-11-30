extern void dbgv(const char*,unsigned);
/* 00441460 err_sys */

void err_sys(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  int_u *piVar1;
  undefined4 local_res4;
  undefined4 local_res8;
  undefined4 local_resc;
  
  local_res4 = param_2;
  local_res8 = param_3;
  local_resc = param_4;
  piVar1 = __errno_location();
  FUN_00441360(1,*piVar1,param_1,&local_res4);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


