/* 00442664 set_dec_to_file */

#define k_dec_out_buf_size 0x40 /* popen output buffer size */
#define k_file_io_err (-1) /* -1: null path / failure */

int set_dec_to_file(char *path,int value)

{
  int popen_rc;
  char cmd_buf [512];
  undefined1 out_buf [68];
  
  if (path == (char *)0x0) {
    return k_file_io_err;
  }
  /* Write the value with echo/cat and return 0 on success. */
  sprintf(cmd_buf,"echo %d > %s && cat %s",value,path,path);
  popen_rc = get_popen_result(cmd_buf,out_buf,k_dec_out_buf_size,1);
  return -(uint)(popen_rc == 0);
}


