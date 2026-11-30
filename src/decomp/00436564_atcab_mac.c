/* 00436564 atcab_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_mac(byte mode,undefined2 key_id,void *challenge,void *mac_out)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 work_buf;
  undefined1 rsp_data [131];

  if (mac_out == (void *)0x0) {
    status = 0xe2;
  }
  else {
    cmd_mode = mode;
    cmd_param1 = key_id;
    if ((mode & 1) == 0) {
      if (challenge == (void *)0x0) {
        return 0xe2;
      }
      memcpy(&work_buf,challenge,0x20);
    }
    status = atMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(10);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&work_buf,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(&work_buf);
            if (status == 0) {
              memcpy(mac_out,rsp_data,0x20);
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}


