/* 0043b6b8 protocol_get_pack_length */

undefined4 protocol_get_pack_length(char *param_1,int_u *param_2,undefined4 *param_3)

{
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_18 (*( ushort (*)[4] )( __frame + 0 ))
  if (*param_1 == 'Z') {
    protocol_get_ver_datalen(local_18,param_1);
    *param_2 = (local_18[0] & 0xfff) + 0x11;
    *param_3 = 0;
  }
  else {
    if (param_1[1] != 'Z') {
      return 1;
    }
    protocol_get_ver_datalen(local_18,param_1 + 1);
    *param_2 = (local_18[0] & 0xfff) + 0x10;
    *param_3 = 1;
  }
  return 0;
}


