/* 0043501c atcab_write */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_write(char zone,undefined2 address,void *data,void *mac)

{
  int status;
  undefined4 aux_u32;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 data_buf [32];
  undefined1 mac_buf [100];

  if (data == (void *)0x0) {
    return 0xe2;
  }
  cmd_mode = zone;
  cmd_param1 = address;
  if (zone < '\0') {
    memcpy(data_buf,data,0x20);
    if (mac != (void *)0x0) {
      memcpy(mac_buf,mac,0x20);
      aux_u32 = 1;
      goto LAB_00435090;
    }
  }
  else {
    memcpy(data_buf,data,4);
  }
  aux_u32 = 0;
LAB_00435090:
  status = atWrite(&cmd_packet,aux_u32);
  if (status == 0) {
    aux_u32 = atGetExecTime(0x14);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(aux_u32);
      status = atreceive(data_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(data_buf);
        }
      }
    }
  }
  atidle();
  return status;
}


