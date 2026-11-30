/* 0043b1e8 protocol_hist_pack_verify */
/* Renamed: param_1 -> pack, iVar1 -> crc_ok, uVar2 -> err */

undefined4 protocol_hist_pack_verify(int pack)

{
  int crc_ok;
  undefined4 err;
  
  crc_ok = verify_crc8(*(int_u *)(pack + 0x38) + 1,0xe);
  err = 0x1d;
  if (crc_ok != 0) {
    crc_ok = verify_crc16(*(int_u *)(pack + 0x38) + 1,*(ushort *)(pack + 0x3e) - 1);
    err = 0x1e;
    if (crc_ok != 0) {
      err = 0;
    }
  }
  return err;
}


