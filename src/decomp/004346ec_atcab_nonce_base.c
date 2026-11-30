/* 004346ec atcab_nonce_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_nonce_base(char nonce_mode,void *nonce_in,void *nonce_out)

{
  int status;
  undefined4 exec_time_ms;
  size_t copy_len;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  cmd_param1 = 0;
  if (nonce_mode == '\x03') {
    copy_len = 0x20;
  }
  else {
    copy_len = 0x14;
  }
  cmd_mode = nonce_mode;
  memcpy(&rsp_packet,nonce_in,copy_len);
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
          if (((status == 0) && (nonce_out != (void *)0x0)) && (0x22 < rsp_size)) {
            memcpy(nonce_out,rsp_data,0x20);
          }
        }
      }
    }
  }
  atidle();
  return status;
}


