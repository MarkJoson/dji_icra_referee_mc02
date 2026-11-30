/* 0043b378 protocol_hist_print_pack_info */

void protocol_hist_print_pack_info(undefined4 param_1,int param_2)

{
  ushort local_18 [6];
  
  protocol_get_ver_datalen(local_18);
  protocol_print_array(param_1,param_2 + 0xe,local_18[0] & 0xfff,"message body");
  return;
}


