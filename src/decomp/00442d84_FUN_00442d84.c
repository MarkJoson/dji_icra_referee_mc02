/* 00442d84 param_fd_copy (was FUN_00442d84) */

#define k_param_copy_buf 0x40 /* copy chunk buffer size */
#define k_param_copy_chunk_max 0x41 /* full-buffer threshold */
#define k_param_copy_err 0xffffffff /* -1: read/write failure */
undefined4 param_fd_copy(int out_fd,int in_fd,size_t count) __asm__("FUN_00442d84");
undefined4 param_fd_copy(int out_fd,int in_fd,size_t count)

{
  size_t chunk_len;
  ssize_t written;
  undefined1 copy_buf [64];
  
  /* Copy count bytes from in_fd to out_fd through a fixed chunk buffer. */
  if ((-1 < out_fd) && (-1 < in_fd)) {
    do {
      if (count == 0) {
        return 0;
      }
      chunk_len = k_param_copy_buf;
      if (((int)count < k_param_copy_chunk_max) && (-1 < (int)count)) {
        chunk_len = count;
      }
      chunk_len = read(in_fd,copy_buf,chunk_len);
      if (chunk_len == 0) {
        return 0;
      }
      if ((int)chunk_len < 0) {
        return k_param_copy_err;
      }
      written = write(out_fd,copy_buf,chunk_len);
      count = count - written;
    } while (-1 < written);
  }
  return k_param_copy_err;
}


