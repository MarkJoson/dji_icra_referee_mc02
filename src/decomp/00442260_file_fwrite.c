/* 00442260 file_fwrite */

#define k_file_io_err 0xffffffff /* -1: open/seek/read/write failure */
#define k_file_rec_size 4 /* 4-byte record granularity */

size_t file_fwrite(char *path,void *buf,size_t count,int offset)

{
  FILE *fp;
  size_t nread;
  int seek_rc;
  
  /* Open, seek to the requested record index, transfer, and close. */
  fp = fopen(path,"a+");
  if (fp == (FILE *)0x0) {
    printf("fopen %s Error\n",path);
    nread = k_file_io_err;
  }
  else {
    seek_rc = fseek(fp,offset << 2,0);
    if (seek_rc < 0) {
      fclose(fp);
      nread = k_file_io_err;
    }
    else {
      nread = fwrite(buf,k_file_rec_size,count,fp);
      fclose(fp);
    }
  }
  return nread;
}


