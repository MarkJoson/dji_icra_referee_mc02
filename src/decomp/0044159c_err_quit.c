extern void dbgv(const char*,unsigned);
/* 0044159c err_quit */

void err_quit(undefined4 fmt)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  err_doit(0,0,fmt);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


