/* 004434dc serial_close */

int serial_close(int fd)

{
  int rc;
  
  rc = close(fd);
  return rc >> 0x1f;
}


