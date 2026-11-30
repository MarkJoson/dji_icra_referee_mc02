/* 0043b268 protocol_hist_tsfm_to_new_v */
/* Renamed: param_1 -> pack, uVar1 -> datalen, sVar2 -> pack_len, local_20 -> old_hdr_word0, local_1c -> old_hdr_b4, local_1b -> old_hdr_b5, local_1a -> old_hdr_b6, local_19 -> old_hdr_b7 ... */

short protocol_hist_tsfm_to_new_v(undefined1 *pack)

{
  uint datalen;
  short pack_len;
  unsigned char __pad16[16]; unsigned char __frame[4111];
#define old_hdr_word0 (*( uint * )( __frame + 0 )) /* was local_20 */
#define old_hdr_b4 (*( undefined1 * )( __frame + 4 )) /* was local_1c */
#define old_hdr_b5 (*( undefined1 * )( __frame + 5 )) /* was local_1b */
#define old_hdr_b6 (*( undefined1 * )( __frame + 6 )) /* was local_1a */
#define old_hdr_b7 (*( undefined1 * )( __frame + 7 )) /* was local_19 */
#define old_hdr_word8 (*( undefined4 * )( __frame + 8 )) /* was local_18 */
#define old_hdr_b12 (*( undefined1 * )( __frame + 12 )) /* was local_14 */
#define datalen_field (*( ushort (*)[4] )( __frame + 16 )) /* was local_10 */

  pack_len = 0;
  if (pack[1] == 'Z') {
    memcpy(&old_hdr_word0,pack + 1,0xe);
    protocol_get_ver_datalen(datalen_field,&old_hdr_word0);
    *pack = old_hdr_word0._0_1_;
    datalen = old_hdr_word0 >> 8 & 0xfff;
    pack[2] = (char)datalen;
    pack[4] = old_hdr_b5;
    pack[5] = old_hdr_b6;
    pack[1] = (byte)(old_hdr_word0 >> 0x10) & 0xf0 | (byte)(datalen >> 8);
    pack[6] = old_hdr_b7;
    pack[7] = (byte)((old_hdr_word8 >> 0x1d) << 5) | (byte)(old_hdr_word8 >> 0x18) & 0x1f;
    pack[8] = old_hdr_word8._1_1_;
    pack[9] = (char)(old_hdr_word8 >> 8);
    pack[0xb] = old_hdr_b4;
    pack[0xe] = old_hdr_b12;
    pack[10] = (char)old_hdr_word0;
    pack[0xd] = (char)old_hdr_word8;
    pack[0xc] = 0;
    pack_len = (datalen_field[0] & 0xfff) + 0x11;
  }
  return pack_len;
}


