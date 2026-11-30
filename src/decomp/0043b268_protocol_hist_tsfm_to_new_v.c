/* 0043b268 protocol_hist_tsfm_to_new_v */

short protocol_hist_tsfm_to_new_v(undefined1 *param_1)

{
  uint uVar1;
  short sVar2;
  unsigned char __pad16[16]; unsigned char __frame[4111];
#define local_20 (*( uint * )( __frame + 0 ))
#define local_1c (*( undefined1 * )( __frame + 4 ))
#define local_1b (*( undefined1 * )( __frame + 5 ))
#define local_1a (*( undefined1 * )( __frame + 6 ))
#define local_19 (*( undefined1 * )( __frame + 7 ))
#define local_18 (*( undefined4 * )( __frame + 8 ))
#define local_14 (*( undefined1 * )( __frame + 12 ))
#define local_10 (*( ushort (*)[4] )( __frame + 16 ))

  sVar2 = 0;
  if (param_1[1] == 'Z') {
    memcpy(&local_20,param_1 + 1,0xe);
    protocol_get_ver_datalen(local_10,&local_20);
    *param_1 = local_20._0_1_;
    uVar1 = local_20 >> 8 & 0xfff;
    param_1[2] = (char)uVar1;
    param_1[4] = local_1b;
    param_1[5] = local_1a;
    param_1[1] = (byte)(local_20 >> 0x10) & 0xf0 | (byte)(uVar1 >> 8);
    param_1[6] = local_19;
    param_1[7] = (byte)((local_18 >> 0x1d) << 5) | (byte)(local_18 >> 0x18) & 0x1f;
    param_1[8] = local_18._1_1_;
    param_1[9] = (char)(local_18 >> 8);
    param_1[0xb] = local_1c;
    param_1[0xe] = local_14;
    param_1[10] = (char)local_20;
    param_1[0xd] = (char)local_18;
    param_1[0xc] = 0;
    sVar2 = (local_10[0] & 0xfff) + 0x11;
  }
  return sVar2;
}


