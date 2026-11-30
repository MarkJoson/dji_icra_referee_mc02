/* 0043b378 protocol_hist_print_pack_info */
/* Renamed: param_1 -> pack_buf, param_2 -> pack, local_18 -> datalen_field */

void protocol_hist_print_pack_info(undefined4 pack_buf,int pack)

{
  unsigned char __pad16[16]; unsigned char __frame[20];
#define datalen_field (*( ushort (*)[6] )( __frame + 0 )) /* was local_18 */
  protocol_get_ver_datalen(datalen_field);
  protocol_print_array(pack_buf,pack + 0xe,datalen_field[0] & 0xfff,"message body");
  return;
}


