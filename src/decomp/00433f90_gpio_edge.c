/* 00433f90 gpio_edge */

int gpio_edge(int gpio_pin,int edge_mode)

{
  int fd;
  size_t edge_len;
  ssize_t write_len;
  int edge_offset;
  char path_buf [64];
  char edge_names_buf [36];
  
  memcpy(edge_names_buf,&k_gpio_edge_mode_names,0x19);
  edge_offset = 0;
  if (edge_mode - 1U < 3) {
    edge_offset = (int)(char)(&k_gpio_edge_mode_offsets)[edge_mode];
  }
  snprintf(path_buf,0x40,"/sys/class/gpio/gpio%d/edge",gpio_pin);
  fd = open(path_buf,1);
  if (fd < 0) {
    edge_offset = -1;
  }
  else {
    edge_len = strlen(edge_names_buf + edge_offset);
    write_len = write(fd,edge_names_buf + edge_offset,edge_len);
    edge_offset = write_len >> 0x1f;
    close(fd);
  }
  return edge_offset;
}


