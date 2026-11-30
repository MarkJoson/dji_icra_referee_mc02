/* 00441518 err_dump */

void err_dump(undefined4 fmt,undefined4 arg0,undefined4 arg1,undefined4 arg2)

{
  int_u *p_errno;
  undefined4 va_arg0;
  undefined4 va_arg1;
  undefined4 va_arg2;
  
  /* fmt + three register varargs, reported together with errno. */
  va_arg0 = arg0;
  va_arg1 = arg1;
  va_arg2 = arg2;
  p_errno = __errno_location();
  err_doit(1,*p_errno,fmt,&va_arg0);
                    /* WARNING: Subroutine does not return */
  abort();
}


