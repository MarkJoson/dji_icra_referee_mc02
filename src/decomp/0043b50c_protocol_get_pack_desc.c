/* 0043b50c protocol_get_pack_desc */
/* Renamed: param_1 -> pack, param_2 -> desc_out, bVar1 -> tmp_byte, uVar2 -> hdr_word, uVar3 -> err, local_18 -> ver_field */

undefined4 protocol_get_pack_desc(char *pack,void *desc_out)

{
  byte tmp_byte;
  undefined2 hdr_word;
  undefined4 err;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define ver_field (*( ushort (*)[6] )( __frame + 0 )) /* was local_18 */
  memset(desc_out,0,0xf);
  if (*pack != 'Z') {
    if (pack[1] != 'Z') {
      return 1;
    }
    pack = pack + 1;
  }
  protocol_get_ver_datalen(ver_field,pack);
  if ((ver_field[0]._0_1_ & 0xf0) == 0x10) {
    memcpy(desc_out,pack,0xf);
    err = 0;
  }
  else {
    err = 0x1c;
    if ((ver_field[0] & 0xf000) == 0) {
      *(char *)((int)desc_out + 6) = pack[7];
      tmp_byte = pack[8];
      *(byte *)((int)desc_out + 7) = *(byte *)((int)desc_out + 7) & 0x1f | tmp_byte & 0xe0;
      *(byte *)((int)desc_out + 7) = tmp_byte & 0xe0 | pack[8] & 0x1fU;
      *(char *)((int)desc_out + 8) = pack[9];
      tmp_byte = pack[10];
      *(byte *)((int)desc_out + 9) = *(byte *)((int)desc_out + 9) & 0x1f | tmp_byte & 0xe0;
      *(byte *)((int)desc_out + 9) = tmp_byte & 0xe0 | pack[10] & 0x1fU;
      *(char *)((int)desc_out + 4) = pack[5];
      *(char *)((int)desc_out + 5) = pack[6];
      hdr_word = *(undefined2 *)(pack + 0xb);
      *(char *)((int)desc_out + 0xe) = (char)((ushort)hdr_word >> 8);
      *(char *)((int)desc_out + 0xd) = (char)hdr_word;
      *(byte *)((int)desc_out + 1) =
           *(byte *)((int)desc_out + 1) & 0xf0 | (byte)((ver_field[0] & 0xfff) >> 8);
      *(char *)((int)desc_out + 2) = (char)(ver_field[0] & 0xfff);
      hdr_word = *(undefined2 *)(pack + 3);
      *(char *)((int)desc_out + 10) = (char)hdr_word;
      *(char *)((int)desc_out + 0xb) = (char)((ushort)hdr_word >> 8);
      err = 0;
    }
  }
  return err;
}


