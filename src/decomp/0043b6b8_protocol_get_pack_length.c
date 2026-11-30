/* 0043b6b8 protocol_get_pack_length */
/* Renamed: param_1 -> pack, param_2 -> len_out, param_3 -> ver_out, local_18 -> ver_field */

undefined4 protocol_get_pack_length(char *pack,int_u *len_out,undefined4 *ver_out)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ver_field (*( ushort (*)[4] )( __frame + 0 )) /* was local_18 */
  if (*pack == 'Z') {
    protocol_get_ver_datalen(ver_field,pack);
    *len_out = (ver_field[0] & 0xfff) + 0x11;
    *ver_out = 0;
  }
  else {
    if (pack[1] != 'Z') {
      return 1;
    }
    protocol_get_ver_datalen(ver_field,pack + 1);
    *len_out = (ver_field[0] & 0xfff) + 0x10;
    *ver_out = 1;
  }
  return 0;
}


