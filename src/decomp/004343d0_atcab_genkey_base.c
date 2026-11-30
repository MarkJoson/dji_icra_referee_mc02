/* 004343d0 atcab_genkey_base */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int atcab_genkey_base(undefined1 genkey_mode,undefined2 key_id,byte *other_data,void *pubkey_out)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[383];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( undefined2 * )( __frame + 3 ))
#define pkt_data0 (*( byte * )( __frame + 5 ))
#define pkt_data1 (*( byte * )( __frame + 6 ))
#define pkt_data2 (*( byte * )( __frame + 7 ))
#define rsp_size (*( ushort * )( __frame + 137 ))

  if (other_data != (byte *)0x0) {
    pkt_data0 = *other_data;
    pkt_data1 = other_data[1];
    pkt_data2 = other_data[2];
  }
  cmd_mode = genkey_mode;
  cmd_param1 = key_id;
  status = atGenKey(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(6);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(&pkt_data0,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(&pkt_data0);
          if (((status == 0) && (pubkey_out != (void *)0x0)) && (4 < pkt_data0)) {
            memcpy(pubkey_out,&pkt_data1,pkt_data0 - 3);
          }
        }
      }
    }
  }
  atidle();
  return status;
}


