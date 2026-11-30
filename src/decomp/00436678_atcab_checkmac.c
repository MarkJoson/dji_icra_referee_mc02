/* 00436678 atcab_checkmac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_checkmac(byte mode,undefined2 key_id,void *challenge,void *response,void *other_data)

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

  undefined1 challenge_buf [32];
  undefined1 response_buf [32];
  undefined1 other_data_buf [68];

  if ((response == (void *)0x0) || (other_data == (void *)0x0)) {
    status = 0xe2;
  }
  else if (((mode & 1) != 0) || (status = 0xe2, challenge != (void *)0x0)) {
    cmd_mode = mode;
    cmd_param1 = key_id;
    if (challenge == (void *)0x0) {
      memset(challenge_buf,0,0x20);
    }
    else {
      memcpy(challenge_buf,challenge,0x20);
    }
    memcpy(response_buf,response,0x20);
    memcpy(other_data_buf,other_data,0xd);
    status = atCheckMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(1);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(challenge_buf,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = (rsp_size == 0) + 0xe6;
          }
          else {
            status = isATCAError(challenge_buf);
          }
        }
      }
    }
    atidle();
  }
  return status;
}


