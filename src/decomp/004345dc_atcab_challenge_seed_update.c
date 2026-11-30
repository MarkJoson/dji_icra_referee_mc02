/* 004345dc atcab_challenge_seed_update */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_challenge_seed_update(void *seed,void *seed_digest)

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

  if (seed == (void *)0x0) {
    status = 0xe2;
  }
  else {
    status = 0xe2;
    if (seed_digest != (void *)0x0) {
      cmd_mode = 0;
      cmd_param1 = 0;
      memcpy(&rsp_packet,seed,0x14);
      status = atNonce(&cmd_packet);
      if (status == 0) {
        exec_time_ms = atGetExecTime(0xb);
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
                memcpy(seed_digest,rsp_data,0x20);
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


