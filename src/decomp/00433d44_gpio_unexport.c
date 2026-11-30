/* 00433d44 gpio_unexport */

int gpio_unexport(int gpio_pin)

{
  int fd;
  size_t num_len;
  ssize_t write_len;
  int result;
  char io_buf [68];
  
  fd = open("/sys/class/gpio/unexport",1);
  if (fd < 0) {
    result = -1;
  }
  else {
    num_len = snprintf(io_buf,0x40,"%d",gpio_pin);
    write_len = write(fd,io_buf,num_len);
    result = write_len >> 0x1f;
    close(fd);
  }
  return result;
}


