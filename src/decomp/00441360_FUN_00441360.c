/* 00441360 err_doit (was FUN_00441360) */

#define k_err_msg_max 0xfff /* vsnprintf bound for the 4100-byte message buffer */
void err_doit(int with_errno,int errnum,char *fmt,__gnuc_va_list ap) __asm__("FUN_00441360");
void err_doit(int with_errno,int errnum,char *fmt,__gnuc_va_list ap)

{
  size_t msg_len;
  char *err_str;
  char msg_buf [4100];
  
  /* Format the message; optionally append ": strerror(errnum)". */
  vsnprintf(msg_buf,k_err_msg_max,fmt,ap);
  if (with_errno != 0) {
    msg_len = strlen(msg_buf);
    err_str = strerror(errnum);
    snprintf(msg_buf + msg_len,k_err_msg_max - msg_len,": %s",err_str);
  }
  strcat(msg_buf,"\r\n");
  fflush(stdout);
  fputs(msg_buf,stderr);
  fflush((FILE *)0x0);
  return;
}


