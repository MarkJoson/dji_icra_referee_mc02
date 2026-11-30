/* 00434068 atcab_sha_send_cmd (was FUN_00434068) */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
int atcab_sha_send_cmd(undefined1 sha_mode,size_t data_len,void *data,void *digest) __asm__("FUN_00434068");
int atcab_sha_send_cmd(undefined1 sha_mode,size_t data_len,void *data,void *digest)

{
  int status;
  undefined4 exec_time_ms;
  int wake_status;
  int ret_status;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[290];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  undefined1 rsp_packet;
  undefined1 rsp_data [131];

  cmd_param1 = (undefined2)data_len;
  cmd_mode = sha_mode;
  memcpy(&rsp_packet,data,data_len);
  status = atSHA(&cmd_packet);
  ret_status = status;
  if (status == 0) {
    exec_time_ms = atGetExecTime(0x10);
    wake_status = atwake();
    if ((wake_status == 0) && (ret_status = atsend(&cmd_packet,cmd_count), ret_status == 0)) {
      atca_delay_ms(exec_time_ms);
      ret_status = atreceive(&rsp_packet,rsp_size);
      if (ret_status == 0) {
        if (rsp_size < 4) {
          ret_status = 0xe7;
          if (rsp_size == 0) goto LAB_00434160;
        }
        else {
          ret_status = isATCAError(&rsp_packet);
          if ((ret_status != 0) || (ret_status = status, rsp_size == 4)) goto LAB_00434160;
          if (rsp_size == 0x23) {
            if (digest != (void *)0x0) {
              memcpy(digest,rsp_data,0x20);
            }
            goto LAB_00434160;
          }
        }
        ret_status = 0xe6;
      }
    }
  }
LAB_00434160:
  atidle();
  return ret_status;
}


