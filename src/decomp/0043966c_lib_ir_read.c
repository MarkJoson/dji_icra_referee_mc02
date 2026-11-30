/* 0043966c lib_ir_read */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

ssize_t lib_ir_read(void *buf)

{
  ssize_t read_len;
  
  if (buf == (void *)0x0) {
    puts("pointer is null");
    return -1;
  }
  read_len = read(g_lib_ir_fd,buf,8);
  return read_len;
}


