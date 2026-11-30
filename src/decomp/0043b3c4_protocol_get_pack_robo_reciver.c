/* 0043b3c4 protocol_get_pack_robo_reciver */

undefined4 protocol_get_pack_robo_reciver(char *param_1,char *param_2,char *param_3)

{
  byte bVar1;
  byte bVar2;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define local_18 (*( byte (*)[8] )( __frame + 0 ))
  if (*param_1 != 'Z') {
    if (param_1[1] != 'Z') {
      return 1;
    }
    param_1 = param_1 + 1;
  }
  protocol_get_ver_datalen(local_18,param_1);
  if ((local_18[0] & 0xf0) == 0x10) {
    if (param_2 != (char *)0x0) {
      *param_2 = param_1[4];
      param_2[1] = param_1[5];
    }
    if (param_3 == (char *)0x0) {
      return 0;
    }
    *param_3 = param_1[6];
    bVar2 = param_3[1] & 0x1fU | param_1[7] & 0xe0U;
    param_3[1] = bVar2;
    bVar1 = param_1[7];
  }
  else {
    if ((local_18[0] & 0xf0) != 0) {
      return 0x1c;
    }
    if (param_2 != (char *)0x0) {
      *param_2 = param_1[5];
      param_2[1] = param_1[6];
    }
    if (param_3 == (char *)0x0) {
      return 0;
    }
    *param_3 = param_1[7];
    bVar2 = param_3[1] & 0x1fU | param_1[8] & 0xe0U;
    param_3[1] = bVar2;
    bVar1 = param_1[8];
  }
  param_3[1] = bVar2 & 0xe0 | bVar1 & 0x1f;
  return 0;
}


