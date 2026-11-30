/* 004367ac atcab_hmac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_hmac(undefined1 mode,undefined2 key_id,void *digest_out)

{
  undefined4 exec_time_ms;
  int wake_status;
  int status;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  status = 0xe2;
  if (digest_out != (void *)0x0) {
    cmd_mode = mode;
    cmd_param1 = key_id;
    status = atHMAC(&cmd_packet);
    if (status == 0) {
      exec_time_ms = atGetExecTime(3);
      wake_status = atwake();
      if ((wake_status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
        atca_delay_ms(exec_time_ms);
        status = atreceive(&rsp_packet,rsp_size);
        if (status == 0) {
          if (rsp_size < 4) {
            status = 0xe7;
            if (rsp_size == 0) goto LAB_00436884;
          }
          else {
            status = isATCAError(&rsp_packet);
            if (status != 0) goto LAB_00436884;
            if (rsp_size == 0x23) {
              memcpy(digest_out,rsp_data,0x20);
              goto LAB_00436884;
            }
          }
          status = 0xe6;
        }
      }
    }
  }
LAB_00436884:
  atidle();
  return status;
}


