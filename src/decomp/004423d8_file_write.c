/* 004423d8 file_write */

#define k_file_io_err (-1) /* -1: open/seek/read/write failure */
#define k_open_write_create 0x101 /* O_WRONLY|O_CREAT */

ssize_t file_write(char *path,void *buf,size_t count,__off_t offset)

{
  int fd;
  ssize_t nread;
  __off_t seek_off;
  
  /* Open, seek to the byte offset, transfer, and close. */
  fd = open(path,k_open_write_create);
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
      nread = write(fd,buf,count);
      close(fd);
    }
  }
  return nread;
}


