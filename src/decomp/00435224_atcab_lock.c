/* 00435224 atcab_lock */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_lock(undefined1 zone,undefined2 crc)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet [132];

  memset(&cmd_packet,0,0x8c);
  cmd_mode = zone;
  cmd_param1 = crc;
  status = atLock(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(9);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(rsp_packet);
        }
      }
    }
  }
  atidle();
  return status;
}


