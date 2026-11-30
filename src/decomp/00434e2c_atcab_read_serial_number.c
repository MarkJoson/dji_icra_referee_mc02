/* 00434e2c atcab_read_serial_number */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_read_serial_number(void *serial_out)

{
  int status;
  undefined1 serial_data [8];
  undefined1 serial_data4 [24];
  
  status = 0xe2;
  if (serial_out != (void *)0x0) {
    status = atcab_read_data(0,0,0,0,serial_data,0x20);
    if (status == 0) {
      memcpy(serial_out,serial_data,4);
      memcpy((void *)((int)serial_out + 4),serial_data4,5);
    }
  }
  return status;
}


