/* 004354dc atcab_gendig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_gendig(char mode,undefined2 key_id,void *other_data,byte other_data_size)

{
  int status;
  int wake_status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 other_data_buf [132];

  if ((other_data_size != 0) && (other_data == (void *)0x0)) {
    return 0xe2;
  }
  cmd_mode = mode;
  cmd_param1 = key_id;
  if (mode == '\x03') {
    exec_time_ms = 0;
    if (0x1f < other_data_size) {
      memcpy(other_data_buf,other_data,0x20);
      exec_time_ms = 0;
    }
  }
  else {
    exec_time_ms = 0;
    if ((mode == '\x02') && (exec_time_ms = 0, 3 < other_data_size)) {
      exec_time_ms = 1;
      memcpy(other_data_buf,other_data,4);
    }
  }
  status = atGenDig(&cmd_packet,exec_time_ms);
  if (status == 0) {
    exec_time_ms = atGetExecTime(5);
    wake_status = atwake();
    if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(other_data_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(other_data_buf);
        }
      }
    }
  }
  atidle();
  return status;
}


