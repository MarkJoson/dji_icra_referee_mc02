/* 00442320 file_read */

#define k_file_io_err (-1) /* -1: open/seek/read/write failure */

ssize_t file_read(char *path,void *buf,size_t count,__off_t offset)

{
  int fd;
  ssize_t nread;
  __off_t seek_off;
  
  /* Open, seek to the byte offset, transfer, and close. */
  fd = open(path,0);
  if (fd < 0) {
    printf("open %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_off = lseek(fd,offset,0);
    if (seek_off < 0) {
      close(fd);
      nread = k_file_io_err;
    }
    else {
      nread = read(fd,buf,count);
      close(fd);
    }
  }
  return nread;
}


