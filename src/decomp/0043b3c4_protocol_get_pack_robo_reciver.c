/* 0043b3c4 protocol_get_pack_robo_reciver */
/* Renamed: param_1 -> pack, param_2 -> robot_out, param_3 -> module_out, bVar1 -> module_byte, bVar2 -> merged, local_18 -> ver_field */

undefined4 protocol_get_pack_robo_reciver(char *pack,char *robot_out,char *module_out)

{
  byte module_byte;
  byte merged;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ver_field (*( byte (*)[8] )( __frame + 0 )) /* was local_18 */
  if (*pack != 'Z') {
    if (pack[1] != 'Z') {
      return 1;
    }
    pack = pack + 1;
  }
  protocol_get_ver_datalen(ver_field,pack);
  if ((ver_field[0] & 0xf0) == 0x10) {
    if (robot_out != (char *)0x0) {
      *robot_out = pack[4];
      robot_out[1] = pack[5];
    }
    if (module_out == (char *)0x0) {
      return 0;
    }
    *module_out = pack[6];
    merged = module_out[1] & 0x1fU | pack[7] & 0xe0U;
    module_out[1] = merged;
    module_byte = pack[7];
  }
  else {
    if ((ver_field[0] & 0xf0) != 0) {
      return 0x1c;
    }
    if (robot_out != (char *)0x0) {
      *robot_out = pack[5];
      robot_out[1] = pack[6];
    }
    if (module_out == (char *)0x0) {
      return 0;
    }
    *module_out = pack[7];
    merged = module_out[1] & 0x1fU | pack[8] & 0xe0U;
    module_out[1] = merged;
    module_byte = pack[8];
  }
  module_out[1] = merged & 0xe0 | module_byte & 0x1f;
  return 0;
}


