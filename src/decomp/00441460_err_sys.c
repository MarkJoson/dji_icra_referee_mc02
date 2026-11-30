extern void dbgv(const char*,unsigned);
/* 00441460 err_sys */

void err_sys(undefined4 fmt,undefined4 arg0,undefined4 arg1,undefined4 arg2)

{
  dbgv("errfn",(unsigned)__builtin_return_address(0));
  int_u *p_errno;
  undefined4 va_arg0;
  undefined4 va_arg1;
  undefined4 va_arg2;
  
  /* fmt + three register varargs, reported with errno, then exit(1). */
  va_arg0 = arg0;
  va_arg1 = arg1;
  va_arg2 = arg2;
  p_errno = __errno_location();
  err_doit(1,*p_errno,fmt,&va_arg0);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


