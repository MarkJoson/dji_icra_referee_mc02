/* 00442728 read_dev_urandom */

int read_dev_urandom(void *buf,size_t len)

{
  int fd;
  ssize_t nread;
  int rc;
  
  /* Fill buf from /dev/urandom; return 0 on success. */
  if ((buf == (void *)0x0) || (fd = open("/dev/urandom",0), fd < 0)) {
    rc = -1;
  }
  else {
    nread = read(fd,buf,len);
    rc = nread >> 0x1f;
    close(fd);
  }
  return rc;
}


