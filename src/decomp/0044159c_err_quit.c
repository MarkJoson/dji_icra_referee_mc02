extern void dbgv(const char*,unsigned);
/* 0044159c err_quit */

void err_quit(undefined4 param_1)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  FUN_00441360(0,0,param_1);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


