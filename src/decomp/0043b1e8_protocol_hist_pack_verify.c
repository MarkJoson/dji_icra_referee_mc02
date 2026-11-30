/* 0043b1e8 protocol_hist_pack_verify */

undefined4 protocol_hist_pack_verify(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = verify_crc8(*(int_u *)(param_1 + 0x38) + 1,0xe);
  uVar2 = 0x1d;
  if (iVar1 != 0) {
    iVar1 = verify_crc16(*(int_u *)(param_1 + 0x38) + 1,*(ushort *)(param_1 + 0x3e) - 1);
    uVar2 = 0x1e;
    if (iVar1 != 0) {
      uVar2 = 0;
    }
  }
  return uVar2;
}


