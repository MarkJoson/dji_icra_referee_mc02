extern void dbgv(const char*,unsigned);
/* 004414e4 err_exit */

void err_exit(undefined4 errnum,undefined4 fmt)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  err_doit(1,errnum,fmt);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


