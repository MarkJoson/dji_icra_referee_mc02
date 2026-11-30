/* 0043b244 protocol_get_ver_datalen */
/* Renamed: param_1 -> ver_out, param_2 -> pack, uVar1 -> hdr_byte1 */

void protocol_get_ver_datalen(undefined1 *ver_out,int pack)

{
  undefined1 hdr_byte1;
  
  hdr_byte1 = *(undefined1 *)(pack + 1);
  *ver_out = *(undefined1 *)(pack + 2);
  ver_out[1] = hdr_byte1;
  return;
}


