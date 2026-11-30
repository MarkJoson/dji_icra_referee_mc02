/* 004434d0 serial_open */

#define k_serial_open_flags 0x882 /* O_RDWR|O_NOCTTY|O_NONBLOCK */

void serial_open(char *dev_path)

{
  open(dev_path,k_serial_open_flags,0);
  return;
}


