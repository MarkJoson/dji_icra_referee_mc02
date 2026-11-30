/* 00434808 atcab_verify */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_verify(char verify_mode,undefined2 key_id,void *message,void *signature,void *other_data)

{
  void *signature_ptr;
  int status;
  undefined4 exec_time_ms;
  size_t copy_len;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 message_buf [64];
  undefined1 signature_buf [68];

  if (message == (void *)0x0) {
    return 0xe2;
  }
  signature_ptr = signature;
  if (((verify_mode == '\x02') || (signature_ptr = other_data, verify_mode == '\x03')) && (signature_ptr == (void *)0x0)) {
    return 0xe2;
  }
  cmd_mode = verify_mode;
  cmd_param1 = key_id;
  memcpy(message_buf,message,0x40);
  if (verify_mode == '\x02') {
    copy_len = 0x40;
  }
  else {
    if (other_data == (void *)0x0) goto LAB_004348a0;
    copy_len = 0x13;
    signature = other_data;
  }
  memcpy(signature_buf,signature,copy_len);
LAB_004348a0:
  status = atVerify(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x13);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(message_buf,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(message_buf);
        }
      }
    }
  }
  atidle();
  return status;
}


