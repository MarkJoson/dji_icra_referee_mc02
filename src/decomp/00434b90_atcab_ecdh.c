/* 00434b90 atcab_ecdh */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_ecdh(undefined2 key_id,void *pub_key,void *shared_secret)

{
  undefined4 exec_time_ms;
  int status;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  if (pub_key == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (shared_secret != (void *)0x0) {
      memset(shared_secret,0,0x20);
      cmd_mode = 0;
      cmd_param1 = key_id;
      memcpy(&rsp_packet,pub_key,0x40);
      status = atECDH(&cmd_packet);
      if (status == 0) {
        exec_time_ms = atGetExecTime(4);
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
                memcpy(shared_secret,rsp_data,0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}


