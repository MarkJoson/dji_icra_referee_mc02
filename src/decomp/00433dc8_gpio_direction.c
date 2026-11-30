/* 00433dc8 gpio_direction */

int gpio_direction(int gpio_pin,int direction)

{
  int fd;
  ssize_t write_len;
  int result;
  char path_buf [64];
  unsigned char __pad16[16]; unsigned char __frame[22];
#define dir_str_head (*( undefined4 * )( __frame + 0 ))
#define dir_str_tail (*( undefined2 * )( __frame + 4 ))
#define dir_str_pad (*( undefined1 * )( __frame + 6 ))

  /* "in" and "out" are packed after path_buf at offset 0x40: "in" at +0,
     "out" at +3. */
  dir_str_head = k_gpio_direction_in_str;
  dir_str_tail = k_gpio_direction_out_str_tail;
  dir_str_pad = k_gpio_direction_str_pad;
  snprintf(path_buf,0x40,"/sys/class/gpio/gpio%d/direction",gpio_pin);
  fd = open(path_buf,1);
  if (fd < 0) {
    result = -1;
  }
  else {
    write_len = write(fd,path_buf + (-(uint)(direction != 0) & 3) + 0x40,(direction != 0) + 2);
    result = write_len >> 0x1f;
    close(fd);
  }
  return result;
}


