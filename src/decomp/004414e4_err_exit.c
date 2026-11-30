extern void dbgv(const char*,unsigned);
/* 004414e4 err_exit */

void err_exit(undefined4 param_1,undefined4 param_2)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  FUN_00441360(1,param_1,param_2);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


