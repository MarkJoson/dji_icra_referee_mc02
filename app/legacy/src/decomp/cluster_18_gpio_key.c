/* Cluster: gpio_key
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00433cc0_gpio_export BYTES=399 SHA256=2a9577cb7a7c3f24958fc95f67f7567376b066a3bf2e103ab8dc94525255f95b ===== */
/* 00433cc0 gpio_export */

int gpio_export(int gpio_pin)

{
  int fd;
  size_t num_len;
  ssize_t write_len;
  int result;
  char io_buf [68];
  
  fd = open("/sys/class/gpio/export",1);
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



/* ===== UNIT END 00433cc0_gpio_export ===== */
/* ===== UNIT BEGIN 00433d44_gpio_unexport BYTES=405 SHA256=5fe59a152e92e0c8c6ac538aa7d22e45d83bfd31b44c14614e7eef95604569c3 ===== */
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



/* ===== UNIT END 00433d44_gpio_unexport ===== */
/* ===== UNIT BEGIN 00433dc8_gpio_direction BYTES=909 SHA256=f566e3a3413cf545783c182cd854117a425ba7906a3186291235d6486c2448b5 ===== */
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



/* ===== UNIT END 00433dc8_gpio_direction ===== */
/* ===== UNIT BEGIN 00433e78_gpio_write BYTES=579 SHA256=820e130e29255f78d7ba899dbf40e6a6fc8a67ca2fb9a6818cf10c67145befa7 ===== */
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



/* ===== UNIT END 00433e78_gpio_write ===== */
/* ===== UNIT BEGIN 00433f0c_gpio_read BYTES=407 SHA256=44c6deff6ca191b443eca6ad1a80b5d72967b5ad2725c3addc3d94c38d454dc1 ===== */
/* 00433f0c gpio_read */

int gpio_read(int gpio_pin)

{
  int fd;
  ssize_t read_len;
  char path_buf [64];
  char value_str [8];
  
  snprintf(path_buf,0x40,"/sys/class/gpio/gpio%d/value",gpio_pin);
  fd = open(path_buf,0);
  if (-1 < fd) {
    read_len = read(fd,value_str,3);
    if (-1 < read_len) {
      close(fd);
      fd = atoi(value_str);
      return fd;
    }
    close(fd);
  }
  return -1;
}

/* ===== UNIT END 00433f0c_gpio_read ===== */
/* ===== UNIT BEGIN 00433f90_gpio_edge BYTES=710 SHA256=c8c4848af94c8bed96fd6561e636e780c05631e93d8c33a7a9971de4d3a6571b ===== */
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



/* ===== UNIT END 00433f90_gpio_edge ===== */
