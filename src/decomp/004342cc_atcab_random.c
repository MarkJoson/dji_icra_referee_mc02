/* 004342cc atcab_random */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_random(void *rand_out)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_packet (*( byte * )( __frame + 5 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_data [131];

  cmd_mode = 0;
  cmd_param1 = 0;
  status = atRandom(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0xe);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = 0xe7;
          if (rsp_size == 0) goto LAB_004343ac;
        }
        else {
          status = isATCAError(&rsp_packet);
          if (status != 0) goto LAB_004343ac;
          if ((rsp_packet <= rsp_size) && (rsp_packet == 0x23)) {
            if (rand_out != (void *)0x0) {
              memcpy(rand_out,rsp_data,0x20);
            }
            goto LAB_004343ac;
          }
        }
        status = 0xe6;
      }
    }
  }
LAB_004343ac:
  atidle();
  return status;
}


