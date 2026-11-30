/* 00434d24 atcab_read_data (was FUN_00434d24) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
int atcab_read_data(byte zone) __asm__("FUN_00434d24");
int atcab_read_data(byte zone)

{
  int status;
  undefined4 exec_time_ms;
  void *read_buf;
  byte read_size;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))
#define read_addr (*( undefined2 * )( __frame + 139 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  status = atcab_get_addr();
  if (status == 0) {
    cmd_mode = zone;
    if (read_size == 0x20) {
      cmd_mode = zone | 0x80;
    }
    cmd_param1 = read_addr;
    status = atRead(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(0xf);
      status = atwake();
      if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&rsp_packet,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(&rsp_packet);
            if (status == 0) {
              memcpy(read_buf,rsp_data,(uint)read_size);
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}


