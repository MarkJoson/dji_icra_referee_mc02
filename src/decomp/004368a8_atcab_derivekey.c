/* 004368a8 atcab_derivekey */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_derivekey(undefined1 mode,undefined2 key_id,void *mac_in)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 mac_in_buf [132];

  cmd_mode = mode;
  cmd_param1 = key_id;
  if (mac_in != (void *)0x0) {
    memcpy(mac_in_buf,mac_in,0x20);
  }
  status = atDeriveKey(&cmd_packet,mac_in != (void *)0x0);
  if (status == 0) {
    exec_time_ms = atGetExecTime(3);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(mac_in_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(mac_in_buf);
        }
      }
    }
  }
  atidle();
  return status;
}


