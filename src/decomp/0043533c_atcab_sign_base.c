/* 0043533c atcab_sign_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_sign_base(undefined1 mode,undefined2 key_id,void *signature)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  int ret_status;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_packet (*( byte * )( __frame + 5 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_data [131];

  if (signature == (void *)0x0) {
    return 0xe2;
  }
  cmd_mode = mode;
  cmd_param1 = key_id;
  status = atSign(&cmd_packet);
  ret_status = status;
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x11);
    wake_status = atwake();
    if ((wake_status == 0) && (ret_status = atsend(&cmd_packet,cmd_count), ret_status == 0)) {
      atca_delay_ms(exec_time_ms);
      ret_status = atreceive(&rsp_packet,rsp_size);
      if (ret_status == 0) {
        if (rsp_size < 4) {
          ret_status = (rsp_size == 0) + 0xe6;
        }
        else {
          ret_status = isATCAError(&rsp_packet);
          if (ret_status == 0) {
            ret_status = status;
            if (4 < rsp_packet) {
              memcpy(signature,rsp_data,rsp_packet - 3);
            }
          }
        }
      }
    }
  }
  atidle();
  return ret_status;
}


