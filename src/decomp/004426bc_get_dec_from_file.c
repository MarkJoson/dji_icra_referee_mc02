/* 004426bc get_dec_from_file */

#define k_file_io_err 0xffffffff /* -1: null path / popen failure */
#define k_dec_out_buf_size 0x40 /* popen output buffer size */

undefined4 get_dec_from_file(char *path,int_u *out_value)

{
  int popen_rc;
  undefined4 rc;
  char cmd_buf [512];
  char out_buf [64];
  
  if (path == (char *)0x0) {
    return k_file_io_err;
  }
  /* Read an integer back through cat and atoi. */
  sprintf(cmd_buf,"cat %s",path);
  popen_rc = get_popen_result(cmd_buf,out_buf,k_dec_out_buf_size,1);
  rc = k_file_io_err;
  if (popen_rc != 0) {
    popen_rc = atoi(out_buf);
    *out_value = popen_rc;
    rc = 0;
  }
  return rc;
}


