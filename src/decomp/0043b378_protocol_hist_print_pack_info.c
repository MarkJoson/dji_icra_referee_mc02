/* 0043b378 protocol_hist_print_pack_info */

void protocol_hist_print_pack_info(undefined4 param_1,int param_2)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( ushort (*)[6] )( __frame + 0 ))
  protocol_get_ver_datalen(local_18);
  protocol_print_array(param_1,param_2 + 0xe,local_18[0] & 0xfff,"message body");
  return;
}


