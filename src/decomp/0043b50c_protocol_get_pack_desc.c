/* 0043b50c protocol_get_pack_desc */

undefined4 protocol_get_pack_desc(char *param_1,void *param_2)

{
  byte bVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( ushort (*)[6] )( __frame + 0 ))
  memset(param_2,0,0xf);
  if (*param_1 != 'Z') {
    if (param_1[1] != 'Z') {
      return 1;
    }
    param_1 = param_1 + 1;
  }
  protocol_get_ver_datalen(local_18,param_1);
  if ((local_18[0]._0_1_ & 0xf0) == 0x10) {
    memcpy(param_2,param_1,0xf);
    uVar3 = 0;
  }
  else {
    uVar3 = 0x1c;
    if ((local_18[0] & 0xf000) == 0) {
      *(char *)((int)param_2 + 6) = param_1[7];
      bVar1 = param_1[8];
      *(byte *)((int)param_2 + 7) = *(byte *)((int)param_2 + 7) & 0x1f | bVar1 & 0xe0;
      *(byte *)((int)param_2 + 7) = bVar1 & 0xe0 | param_1[8] & 0x1fU;
      *(char *)((int)param_2 + 8) = param_1[9];
      bVar1 = param_1[10];
      *(byte *)((int)param_2 + 9) = *(byte *)((int)param_2 + 9) & 0x1f | bVar1 & 0xe0;
      *(byte *)((int)param_2 + 9) = bVar1 & 0xe0 | param_1[10] & 0x1fU;
      *(char *)((int)param_2 + 4) = param_1[5];
      *(char *)((int)param_2 + 5) = param_1[6];
      uVar2 = *(undefined2 *)(param_1 + 0xb);
      *(char *)((int)param_2 + 0xe) = (char)((ushort)uVar2 >> 8);
      *(char *)((int)param_2 + 0xd) = (char)uVar2;
      *(byte *)((int)param_2 + 1) =
           *(byte *)((int)param_2 + 1) & 0xf0 | (byte)((local_18[0] & 0xfff) >> 8);
      *(char *)((int)param_2 + 2) = (char)(local_18[0] & 0xfff);
      uVar2 = *(undefined2 *)(param_1 + 3);
      *(char *)((int)param_2 + 10) = (char)uVar2;
      *(char *)((int)param_2 + 0xb) = (char)((ushort)uVar2 >> 8);
      uVar3 = 0;
    }
  }
  return uVar3;
}


