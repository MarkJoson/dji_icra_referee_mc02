/* 00433e78 gpio_write */

int gpio_write(int gpio_pin,int value)

{
  int fd;
  ssize_t write_len;
  int result;
  char path_buf [64];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define value_str (*( char (*)[12] )( __frame + 0 ))
  value_str[0] = '0';
  value_str[1] = '1';
  value_str[2] = 0;
  snprintf(path_buf,0x40,"/sys/class/gpio/gpio%d/value",gpio_pin);
  fd = open(path_buf,1);
  if (fd < 0) {
    result = -1;
  }
  else {
    write_len = write(fd,path_buf + (value != 0) + 0x40,1);
    result = write_len >> 0x1f;
    close(fd);
  }
  return result;
}


