/* 004341c8 atcab_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_info(void *info_buf)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  cmd_mode = 0;
  cmd_param1 = 0;
  if (info_buf == (void *)0x0) {
    status = 0xe2;
    goto LAB_00434298;
  }
  status = atInfo(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(8);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&rsp_packet,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
          goto LAB_00434298;
        }
        status = isATCAError(&rsp_packet);
        if (status == 0) {
          memcpy(info_buf,rsp_data,4);
          goto LAB_00434298;
        }
      }
    }
  }
  if (status == 0xf0) {
    return 0xf0;
  }
LAB_00434298:
  atidle();
  return status;
}


